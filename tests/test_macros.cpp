#include <algorithm>
#include <cstdlib>
#include <ostream>
#include <overseas/macros.h>
#include <iostream>
#include <limits>
#include <type_traits>

static_assert(sizeof(u8) == 1 && std::is_unsigned_v<u8>);
static_assert(sizeof(s8) == 1 && std::is_signed_v<s8>);

static_assert(sizeof(u16) == 2 && std::is_unsigned_v<u16>);
static_assert(sizeof(s16) == 2 && std::is_signed_v<s16>);

static_assert(sizeof(u32) == 4 && std::is_unsigned_v<u32>);
static_assert(sizeof(s32) == 4 && std::is_signed_v<s32>);

static_assert(sizeof(u64) == 8 && std::is_unsigned_v<u64>);
static_assert(sizeof(s64) == 8 && std::is_signed_v<s64>);

static_assert(INVALID8 == MAX_U8);
static_assert(INVALID16 == MAX_U16);
static_assert(INVALID32 == MAX_U32);
static_assert(INVALID64 == MAX_U64);

static_assert(MAX_U8 == std::numeric_limits<u8>::max());
static_assert(MAX_U16 == std::numeric_limits<u16>::max());
static_assert(MAX_U32 == std::numeric_limits<u32>::max());
static_assert(MAX_U64 == std::numeric_limits<u64>::max());

void test_types_and_constants() {
    ASSERT_NOEFFECT(sizeof(u8) == 1 && std::is_unsigned_v<u8>);
    ASSERT_NOEFFECT(sizeof(s8) == 1 && std::is_signed_v<s8>);

    ASSERT_NOEFFECT(sizeof(u16) == 2 && std::is_unsigned_v<u16>);
    ASSERT_NOEFFECT(sizeof(s16) == 2 && std::is_signed_v<s16>);

    ASSERT_NOEFFECT(sizeof(u32) == 4 && std::is_unsigned_v<u32>);
    ASSERT_NOEFFECT(sizeof(s32) == 4 && std::is_signed_v<s32>);

    ASSERT_NOEFFECT(sizeof(u64) == 8 && std::is_unsigned_v<u64>);
    ASSERT_NOEFFECT(sizeof(s64) == 8 && std::is_signed_v<s64>);

    ASSERT_NOEFFECT(INVALID8 == MAX_U8);
    ASSERT_NOEFFECT(INVALID16 == MAX_U16);
    ASSERT_NOEFFECT(INVALID32 == MAX_U32);
    ASSERT_NOEFFECT(INVALID64 == MAX_U64);

    ASSERT_RETNONE(MAX_U8 == std::numeric_limits<u8>::max());
    ASSERT_RETNONE(MAX_U16 == std::numeric_limits<u16>::max());
    ASSERT_RETNONE_INFO(MAX_U32 == std::numeric_limits<u32>::max(), "This is a fast for ASSERT_RETNONE_INFO macro");
    ASSERT_RETNONE_INFO(MAX_U64 == std::numeric_limits<u64>::max(), "This is a fast for ASSERT_RETNONE_INFO macro");
}

[[nodiscard]] int test_assert_retval() {
    ASSERT_RETVAL(false, -1);
    return 0;
}

[[nodiscard]] int test_assert_retval_info() {
    ASSERT_RETVAL_INFO(false, -1, "This should not trigger as assertion.");
    return 0;
}

void test_assert_macros() {
    ASSERT_NOEFFECT_INFO(true, "This should not trigger an assertion.");
    int nerver_reached_condition = 5;
    int i = 0;
    for (i = 0; i < 10; ++i) {
        ASSERT_CONTINUE(i != nerver_reached_condition);
    }
    std::cout << "A-----------------------------------:" << i << std::endl;
    for (i = 0; i < 10; ++i) {
        ASSERT_CONTINUE_INFO(i != nerver_reached_condition, "Loop index should not be" << i);
    }
    std::cout << "B-----------------------------------:" << i << std::endl;
    for (i = 0; i < 10; ++i) {
        ASSERT_BREAK(i != nerver_reached_condition);
    }
    std::cout << "C-----------------------------------:" << i << std::endl;
    for (i = 0; i < 10; ++i) {
        ASSERT_BREAK_INFO(i != nerver_reached_condition, "Loop index should not be" << i);
    }
    std::cout << "D-----------------------------------:" << i << std::endl;
    for (i = 0; i < 10; ++i) {
        ASSERT_NOEFFECT(i != nerver_reached_condition);
    }
    std::cout << "E-----------------------------------:" << i << std::endl;
    for (i = 0; i < 10; ++i) {
        ASSERT_NOEFFECT_INFO(i != nerver_reached_condition, "Loop index should not be" << i);
    }
    std::cout << "E-----------------------------------:" << i << std::endl;
}

int main() {
#ifdef OVERSEAS_DEBUG
    std::cout << "This program is comiled in debug mode.Assert will terminate the program on failure." << std::endl;
#endif

#ifdef NDEBUG
    std::cout << "This program is comiled in release mode.Assert will do nothing on failure." << std::endl;
#endif

    test_types_and_constants();
    test_assert_macros();

    auto retval = test_assert_retval();
    std::cout << "test_assert_retval returned: " << retval << std::endl;
    retval = test_assert_retval_info();
    std::cout << "test_assert_retval_info returned: " << retval << std::endl;

    return EXIT_SUCCESS;
}
