#ifndef OVERSEAS_SRC_LOGGER_FORMATTER_H
#define OVERSEAS_SRC_LOGGER_FORMATTER_H

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "logger/buffer.h"
#include "logger/buffer_config.h"
#include "logger/log_record.h"

namespace overseas::detail {
using FormattedRecordBuffer = InlineBuffer<FORMATTED_RECORD_INLINE_CAPACITY>;

class Formatter final {
public:
  class FormatItem {
  public:
    virtual ~FormatItem() = default;
    virtual void format(const LogRecordView &record,
                        FormattedRecordBuffer &output) const noexcept = 0;
  };

  explicit Formatter(std::string_view pattern);

  void format(const LogRecordView &record,
              FormattedRecordBuffer &output) const noexcept;

  [[nodiscard]] const std::string &getPattern() const noexcept {
    return m_pattern;
  }

private:
  std::string m_pattern = "";
  std::vector<std::unique_ptr<FormatItem>> m_items;

  int parse() noexcept;

  void addLiteral(std::string &literal) noexcept;
};
} // namespace overseas::detail

#endif
