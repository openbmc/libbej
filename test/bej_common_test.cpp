#include "bej_common.h"

#include <gmock/gmock-matchers.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace libbej
{

TEST(BejCommonTest, BejGetUnsignedIntegerTest)
{
    constexpr uint8_t bytes[] = {0xab, 0xcd, 0xef, 0x12,
                                 0x13, 0x65, 0x23, 0x89};
    EXPECT_THAT(bejGetUnsignedInteger(bytes, /*numOfBytes=*/1), 0xab);
    EXPECT_THAT(bejGetUnsignedInteger(bytes, /*numOfBytes=*/2), 0xcdab);
    EXPECT_THAT(bejGetUnsignedInteger(bytes, /*numOfBytes=*/5), 0x1312efcdab);
    EXPECT_THAT(bejGetUnsignedInteger(bytes, /*numOfBytes=*/8),
                0x8923651312efcdab);
}

TEST(BejCommonTest, BejGetNnintTest)
{
    constexpr uint8_t nnint1[] = {0x03, 0xcd, 0xef, 0x12};
    constexpr uint8_t nnint2[] = {0x08, 0xab, 0xcd, 0xef, 0x12,
                                  0x13, 0x65, 0x23, 0x89};
    EXPECT_THAT(bejGetNnint(nnint1), 0x12efcd);
    EXPECT_THAT(bejGetNnint(nnint2), 0x8923651312efcdab);
}

TEST(BejCommonTest, BejGetNnintSizeTest)
{
    constexpr uint8_t nnint1[] = {0x03, 0xcd, 0xef, 0x12};
    constexpr uint8_t nnint2[] = {0x08, 0xab, 0xcd, 0xef, 0x12,
                                  0x13, 0x65, 0x23, 0x89};
    EXPECT_THAT(bejGetNnintSize(nnint1), 4);
    EXPECT_THAT(bejGetNnintSize(nnint2), 9);
}

TEST(BejCommonTest, BejGetNnintWithBoundsCheckTest)
{
    constexpr uint8_t nnint1[] = {0x03, 0xcd, 0xef, 0x12};
    constexpr uint8_t nnint2[] = {0x08, 0xab, 0xcd, 0xef, 0x12,
                                  0x13, 0x65, 0x23, 0x89};
    constexpr uint8_t nnintZeroBytes[] = {0x00};
    uint64_t value = 0;

    EXPECT_THAT(bejGetNnintWithBoundsCheck(nnint1, sizeof(nnint1), &value), 0);
    EXPECT_THAT(value, 0x12efcd);
    EXPECT_THAT(bejGetNnintWithBoundsCheck(nnint2, sizeof(nnint2), &value), 0);
    EXPECT_THAT(value, 0x8923651312efcdab);
    EXPECT_THAT(bejGetNnintWithBoundsCheck(nnintZeroBytes,
                                           sizeof(nnintZeroBytes), &value),
                0);
    EXPECT_THAT(value, 0);
}

TEST(BejCommonTest, BejGetNnintWithBoundsCheckInvalidTest)
{
    constexpr uint8_t nnint[] = {0x03, 0xcd, 0xef, 0x12};
    // Value is larger than 8 bytes.
    constexpr uint8_t nnintTooLarge[] = {0x09, 0x01, 0x02, 0x03, 0x04,
                                         0x05, 0x06, 0x07, 0x08, 0x09};
    // Number of value bytes is 0xff.
    constexpr uint8_t nnintMaxSize[] = {0xff, 0x01};
    uint64_t value = 0;

    // No room for the first byte.
    EXPECT_THAT(bejGetNnintWithBoundsCheck(nnint, 0, &value),
                bejErrorInvalidSize);
    // Only the first byte is available.
    EXPECT_THAT(bejGetNnintWithBoundsCheck(nnint, 1, &value),
                bejErrorInvalidSize);
    // Last value byte is not available.
    EXPECT_THAT(bejGetNnintWithBoundsCheck(nnint, sizeof(nnint) - 1, &value),
                bejErrorInvalidSize);
    EXPECT_THAT(bejGetNnintWithBoundsCheck(nnintTooLarge, sizeof(nnintTooLarge),
                                           &value),
                bejErrorInvalidSize);
    EXPECT_THAT(
        bejGetNnintWithBoundsCheck(nnintMaxSize, sizeof(nnintMaxSize), &value),
        bejErrorInvalidSize);
}

TEST(BejCommonTest, BejGetNnintWithBoundsCheckNullTest)
{
    constexpr uint8_t nnint[] = {0x03, 0xcd, 0xef, 0x12};
    uint64_t value = 0;

    EXPECT_THAT(bejGetNnintWithBoundsCheck(nullptr, sizeof(nnint), &value),
                bejErrorNullParameter);
    EXPECT_THAT(bejGetNnintWithBoundsCheck(nnint, sizeof(nnint), nullptr),
                bejErrorNullParameter);
}

} // namespace libbej
