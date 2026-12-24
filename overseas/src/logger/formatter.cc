#include "logger/formatter.h"
#include "logger/log_record.h"
#include "overseas/log_level.h"
#include "overseas/macros.h"
#include <array>
#include <charconv>
#include <chrono>
#include <cstddef>
#include <ctime>
#include <exception>
#include <memory>
#include <regex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>
#include <utility>

namespace overseas::detail {
constexpr std::string_view DEFAULT_DATE_FORMAT = "%Y-%m-%d %H:%M:%S";

Formatter::Formatter(std::string_view pattern) : m_pattern(pattern) {
  if (parse()) {
    throw std::invalid_argument("invalid log format, parse failed.");
  }
}

void Formatter::format(const LogRecordView &record,
                       FormattedRecordBuffer &output) const {
  for (const auto &item : m_items) {
    item->format(record, output);
  }
}

template <typename T>
void AppendInteger(FormattedRecordBuffer &output, T value) noexcept {
  std::array<char, 24> buffer{};
  const auto result =
      std::to_chars(buffer.data(), buffer.data() + buffer.size(), value);
  ASSERT_RETNONE_INFO(result.ec == std::errc(),
                      "trans " << value << " to chars failed.");
  output.append(buffer.data(),
                static_cast<std::size_t>(result.ptr - buffer.data()));
}

class LiteralFormatItem final : public Formatter::FormatItem {
public:
  explicit LiteralFormatItem(std::string value) : m_value(std::move(value)) {}

  void format(const LogRecordView &,
              FormattedRecordBuffer &output) const noexcept override {
    output.append(m_value);
  }

private:
  std::string m_value;
};

class MessageFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const noexcept override {
    output.append(record.m_message);
  }
};

class LevelFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const noexcept override {
    output.append(LogLevel::ToString(record.m_level));
  }
};

class ElapsedFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const noexcept override {
    AppendInteger(output, std::chrono::duration_cast<std::chrono::milliseconds>(
                              record.m_elapsed)
                              .count());
  }
};

class LoggerNameFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const noexcept override {
    output.append(record.m_loggerName);
  }
};

class ThreadIdFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const noexcept override {
    AppendInteger(output, record.m_threadId);
  }
};

class NewLineFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &,
              FormattedRecordBuffer &output) const noexcept override {
    output.append('\n');
  }
};

class DateTimeFormatItem final : public Formatter::FormatItem {
public:
  explicit DateTimeFormatItem(std::string_view format)
      : m_format(format.empty() ? DEFAULT_DATE_FORMAT : format) {}

  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const override {
    static thread_local std::time_t last_second = -1;
    static thread_local std::string last_format;
    static thread_local char cached_date_time[64] = {'\0'};
    static thread_local std::size_t cached_size = 0;

    const auto second =
        std::chrono::floor<std::chrono::seconds>(record.m_timestamp);
    const std::time_t current_second =
        std::chrono::system_clock::to_time_t(second);
    if (current_second != last_second || last_format != m_format) {
      std::tm buffer{};
#if defined(_WIN32)
      const errno_t result = localtime_s(&buffer, &current_second);
      ASSERT_RETNONE_INFO(result == 0,
                          "failed to convert log time to local time.");
#else
      const std::tm *result = localtime_r(&current_second, &buffer);
      ASSERT_RETNONE_INFO(result != nullptr,
                          "failed to convert log time to local time.");
#endif
      const std::size_t size =
          std::strftime(cached_date_time, sizeof(cached_date_time),
                        m_format.c_str(), &buffer);
      ASSERT_RETNONE_INFO(size != 0, "failed to format log time.");
      last_second = current_second;
      last_format = m_format;
      cached_size = size;
    }
    output.append(cached_date_time, cached_size);
  }

private:
  std::string m_format;
};

class MicrosecondsFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const noexcept override {
    using namespace std::chrono;
    auto fraction = record.m_timestamp.time_since_epoch() % seconds{1};
    if (fraction < seconds::zero()) {
      fraction += seconds{1};
    }
    std::array<char, MICROSECONDS_WIDTH> digits{};
    auto remaining =
        static_cast<u32>(duration_cast<microseconds>(fraction).count());
    for (std::size_t index = digits.size(); index-- > 0;) {
      digits[index] = static_cast<char>('0' + remaining % 10);
      remaining /= 10;
    }
    output.append(digits.data(), digits.size());
  }

private:
  static constexpr std::size_t MICROSECONDS_WIDTH = 6;
};

class FileNameFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const override {
    output.append(record.m_fileName);
  }
};

class LineFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const override {
    AppendInteger(output, record.m_line);
  }
};

class TabFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &,
              FormattedRecordBuffer &output) const override {
    output.append('\t');
  }
};

class FiberIdFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const override {
    AppendInteger(output, record.m_fiberId);
  }
};

class ThreadNameFormatItem final : public Formatter::FormatItem {
public:
  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const override {
    output.append(record.m_threadName);
  }
};

using FormatItemFactory =
    std::unique_ptr<Formatter::FormatItem> (*)(std::string_view);

template <typename Item>
[[nodiscard]] std::unique_ptr<Formatter::FormatItem>
CreateSimpleFormatItem(std::string_view) {
  return std::make_unique<Item>();
}

template <typename Item>
[[nodiscard]] std::unique_ptr<Formatter::FormatItem>
CreateConfigurdFormatItem(std::string_view format) {
  return std::make_unique<Item>(format);
}

[[nodiscard]] const std::unordered_map<char, FormatItemFactory> &
GetFormatItemFactories() {
  static const std::unordered_map<char, FormatItemFactory>
      FORMAT_ITEM_FACTORIES{
          {'m', &CreateSimpleFormatItem<MessageFormatItem>},
          {'p', &CreateSimpleFormatItem<LevelFormatItem>},
          {'r', &CreateSimpleFormatItem<ElapsedFormatItem>},
          {'c', &CreateSimpleFormatItem<LoggerNameFormatItem>},
          {'t', &CreateSimpleFormatItem<ThreadIdFormatItem>},
          {'n', &CreateSimpleFormatItem<NewLineFormatItem>},
          {'d', &CreateConfigurdFormatItem<DateTimeFormatItem>},
          {'u', &CreateSimpleFormatItem<MicrosecondsFormatItem>},
          {'f', &CreateSimpleFormatItem<FileNameFormatItem>},
          {'l', &CreateSimpleFormatItem<LineFormatItem>},
          {'T', &CreateSimpleFormatItem<TabFormatItem>},
          {'F', &CreateSimpleFormatItem<FiberIdFormatItem>},
          {'N', &CreateSimpleFormatItem<ThreadNameFormatItem>},
  };
  return FORMAT_ITEM_FACTORIES;
}

[[nodiscard]] std::unique_ptr<Formatter::FormatItem>
CreateFormatItem(char directive, std::string_view format) {
  const auto &factories = GetFormatItemFactories();
  const auto it = factories.find(directive);
  ASSERT_RETVAL_INFO(it != factories.end(), nullptr,
                     "unknown logger format directive: " << directive);
  return it->second(format);
};

void Formatter::addLiteral(std::string &literal) {
  if (literal.empty()) {
    return;
  }
  m_items.push_back(std::make_unique<LiteralFormatItem>(std::move(literal)));
  literal.clear();
};

int Formatter::parse() {
  std::string literal;
  for (std::size_t index = 0; index < m_pattern.size(); ++index) {
    if (m_pattern[index] != '%') {
      literal.push_back(m_pattern[index]);
      continue;
    }
    ASSERT_RETVAL_INFO(
        index + 1 < m_pattern.size(), -1,
        "logger format pattern ends with an incomplete directive");

    const char directive = m_pattern[++index];
    if (directive == '%') {
      literal.push_back('%');
      continue;
    }
    addLiteral(literal);
    std::string_view item_format;
    if (index + 1 < m_pattern.size() && m_pattern[index + 1] == '{') {
      const std::size_t closing_brace = m_pattern.find('}', index + 2);
      ASSERT_RETVAL_INFO(closing_brace != std::string::npos &&
                             closing_brace != (index + 2) - 2,
                         -2, "missing a closing brace or empty");
      item_format = std::string_view(m_pattern).substr(
          index + 2, closing_brace - index - 2);
      index = closing_brace;
    }
    m_items.push_back(CreateFormatItem(directive, item_format));
  }
  addLiteral(literal);

  for (const auto &item : m_items) {
    ASSERT_RETVAL_INFO(item != nullptr, -3,
                       "logger formatter contains a null format item");
  }
  return 0;
}
} // namespace overseas::detail
