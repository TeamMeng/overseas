#ifndef OVERSEAS_SRC_LOGGER_LOG_RECORD_H
#define OVERSEAS_SRC_LOGGER_LOG_RECORD_H

#include <chrono>
#include <string_view>

#include <overseas/log_level.h>
#include <overseas/macros.h>

namespace overseas::detail {
struct LogRecordView {
  LogLevel::Level m_level = LogLevel::Level::LOG_LV_DEBUG;
  std::string_view m_loggerName = "";
  std::string_view m_message = "";
  std::chrono::system_clock::time_point m_timestamp;
  std::chrono::steady_clock::duration m_elapsed;
  u64 m_threadId = 0;
  u64 m_fiberId = 0;
  std::string_view m_threadName = "";
  std::string_view m_fileName = "";
  u32 m_line = 0;
};
} // namespace overseas::detail

#endif
