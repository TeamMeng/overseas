#include "logger/formatter.h"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>

namespace {
using namespace std::chrono_literals;
using overseas::detail::Formatter;

std::string FormatAt(const Formatter &formatter,
                     std::chrono::microseconds offset) {
  overseas::detail::LogRecordView record{};
  record.m_timestamp = std::chrono::system_clock::time_point{} + offset;
  overseas::detail::FormattedRecordBuffer output;
  formatter.format(record, output);
  return std::string(output.view());
}
} // namespace

int main() {
  constexpr struct {
    std::chrono::microseconds offset;
    std::string_view expected;
  } cases[] = {
      {-1000001us, "999999"}, {-1s, "000000"}, {-999958us, "000042"},
      {-1us, "999999"},       {0us, "000000"}, {42us, "000042"},
      {999999us, "999999"},   {1s, "000000"},
  };

  const Formatter micros("%u");
  bool passed = true;
  for (const auto &[offset, expected] : cases) {
    const auto actual = FormatAt(micros, offset);
    if (actual != expected) {
      std::cerr << offset.count() << "us expected " << expected << ", got "
                << actual << '\n';
      passed = false;
    }
  }

#if !defined(_WIN32)
  // The Windows CRT does not support negative time_t values in localtime_s.
  const Formatter timestamp("%d.%u");
  const auto expected = FormatAt(Formatter("%d"), -1s) + ".999999";
  const auto actual = FormatAt(timestamp, -1us);
  if (actual != expected) {
    std::cerr << "-1us expected " << expected << ", got " << actual << '\n';
    passed = false;
  }
#endif

  return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
