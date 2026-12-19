#ifndef OVERSEAS_INCLUDE_OVERSEAS_MACROS_H
#define OVERSEAS_INCLUDE_OVERSEAS_MACROS_H

#include <cassert>
#include <cstdint>
#include <iostream> // IWYU pragma: keep

#define OVERSEAS_ASSERT_FAIL(expr_str)                                         \
  do {                                                                         \
    std::cerr << __FILE__ << ":" << __LINE__                                   \
              << " ASSERT FAILED: " << (expr_str) << "\nStacktrace: to do\n";  \
    assert(false && (expr_str));                                               \
  } while (0)

#define OVERSEAS_ASSERT_FAIL_INFO(expr_str, w)                                 \
  do {                                                                         \
    std::cerr << __FILE__ << ":" << __LINE__ << " Assert " << (expr_str)       \
              << " failed. [" << w << "].\nStacktrace: to do\n";               \
    assert(false && (expr_str));                                               \
  } while (0)

#define OVERSEAS_ASSERT(x)                                                     \
  do {                                                                         \
    if (!(x)) [[unlikely]] {                                                   \
      OVERSEAS_ASSERT_FAIL(#x);                                                \
    }                                                                          \
  } while (0)

#define OVERSEAS_ASSERT_INFO(x, w)                                             \
  do {                                                                         \
    if (!(x)) [[unlikely]] {                                                   \
      OVERSEAS_ASSERT_FAIL_INFO(#x, w);                                        \
    }                                                                          \
  } while (0)

#define ASSERT_RETVAL(x, val)                                                  \
  do {                                                                         \
    if (x) [[likely]]                                                          \
      break;                                                                   \
    OVERSEAS_ASSERT_FAIL(#x);                                                  \
    return val;                                                                \
  } while (0)

#define ASSERT_RETVAL_INFO(x, val, info)                                       \
  do {                                                                         \
    if (x) [[likely]]                                                          \
      break;                                                                   \
    OVERSEAS_ASSERT_FAIL_INFO(#x, info);                                       \
    return val;                                                                \
  } while (0)

#define ASSERT_RETNONE(x)                                                      \
  do {                                                                         \
    if (x) [[likely]]                                                          \
      break;                                                                   \
    OVERSEAS_ASSERT_FAIL(#x);                                                  \
    return;                                                                    \
  } while (0)

#define ASSERT_RETNONE_INFO(x, info)                                           \
  do {                                                                         \
    if (x) [[likely]]                                                          \
      break;                                                                   \
    OVERSEAS_ASSERT_FAIL_INFO(#x, info);                                       \
    return;                                                                    \
  } while (0)

#define ASSERT_NOEFFECT(x)                                                     \
  do {                                                                         \
    if (x) [[likely]]                                                          \
      break;                                                                   \
    OVERSEAS_ASSERT_FAIL(#x);                                                  \
  } while (0)

#define ASSERT_NOEFFECT_INFO(x, info)                                          \
  do {                                                                         \
    if (x) [[likely]]                                                          \
      break;                                                                   \
    OVERSEAS_ASSERT_FAIL_INFO(#x, info);                                       \
  } while (0)

#define ASSERT_CONTINUE(x)                                                     \
  if (!(x)) [[unlikely]] {                                                     \
    OVERSEAS_ASSERT_FAIL(#x);                                                  \
    continue;                                                                  \
  } else                                                                       \
    (void)0

#define ASSERT_CONTINUE_INFO(x, info)                                          \
  if (!(x)) [[unlikely]] {                                                     \
    OVERSEAS_ASSERT_FAIL_INFO(#x, info);                                       \
    continue;                                                                  \
  } else                                                                       \
    (void)0

#define ASSERT_BREAK(x)                                                        \
  if (!(x)) [[unlikely]] {                                                     \
    OVERSEAS_ASSERT_FAIL(#x);                                                  \
    break;                                                                     \
  } else                                                                       \
    (void)0

#define ASSERT_BREAK_INFO(x, info)                                             \
  if (!(x)) [[unlikely]] {                                                     \
    OVERSEAS_ASSERT_FAIL_INFO(#x, info);                                       \
    break;                                                                     \
  } else                                                                       \
    (void)0

#define INVALID64 (~0ULL)
#define INVALID32 0xFFFFFFFF
#define INVALID16 0xFFFF
#define INVALID8 0xFF

#define MAX_U8 0xFF
#define MAX_U16 0xFFFF
#define MAX_U32 0xFFFFFFFF
#define MAX_U64 (~0ULL)

using u8 = uint8_t;
using s8 = int8_t;
using u16 = uint16_t;
using s16 = int16_t;
using u32 = uint32_t;
using s32 = int32_t;
using u64 = uint64_t;
using s64 = int64_t;

#endif
