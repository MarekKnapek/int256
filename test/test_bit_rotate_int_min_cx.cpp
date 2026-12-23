// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Constant evaluation twin of test_bit_rotate_int_min.cpp.
// Negating INT_MIN in int is signed overflow, which is not a constant expression.

#include <boost/int256.hpp>
#include <climits>
#include <cstdint>

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable:4307)
#endif

namespace {

constexpr boost::int256::uint256 x {UINT64_C(0x0123456789abcdef), UINT64_C(0xfedcba9876543210),
                                    UINT64_C(0x0f1e2d3c4b5a6978), UINT64_C(0x8796a5b4c3d2e1f0)};

// The count INT_MIN is a multiple of 256, so the rotation is the identity
static_assert(boost::int256::rotl(x, INT_MIN) == x, "rotl by INT_MIN");
static_assert(boost::int256::rotr(x, INT_MIN) == x, "rotr by INT_MIN");

// INT_MIN + 128 is a rotation by 128, which swaps the halves
constexpr boost::int256::uint256 swapped {UINT64_C(0x0f1e2d3c4b5a6978), UINT64_C(0x8796a5b4c3d2e1f0),
                                          UINT64_C(0x0123456789abcdef), UINT64_C(0xfedcba9876543210)};

static_assert(boost::int256::rotl(x, INT_MIN + 128) == swapped, "rotl by INT_MIN + 128");
static_assert(boost::int256::rotr(x, INT_MIN + 128) == swapped, "rotr by INT_MIN + 128");

// INT_MIN + 1 is a rotation by 1
constexpr boost::int256::uint256 left_1 {UINT64_C(0x02468acf13579bdf), UINT64_C(0xfdb97530eca86420),
                                         UINT64_C(0x1e3c5a7896b4d2f1), UINT64_C(0x0f2d4b6987a5c3e0)};
constexpr boost::int256::uint256 right_1 {UINT64_C(0x0091a2b3c4d5e6f7), UINT64_C(0xff6e5d4c3b2a1908),
                                          UINT64_C(0x078f169e25ad34bc), UINT64_C(0x43cb52da61e970f8)};

static_assert(boost::int256::rotl(x, INT_MIN + 1) == left_1, "rotl by INT_MIN + 1");
static_assert(boost::int256::rotr(x, INT_MIN + 1) == right_1, "rotr by INT_MIN + 1");

// INT_MAX is a rotation by 255, which is the opposite rotation by 1
static_assert(boost::int256::rotl(x, INT_MAX) == right_1, "rotl by INT_MAX");
static_assert(boost::int256::rotr(x, INT_MAX) == left_1, "rotr by INT_MAX");

// Negative counts that do not overflow when negated
static_assert(boost::int256::rotl(x, -1) == right_1, "rotl by -1");
static_assert(boost::int256::rotr(x, -1) == left_1, "rotr by -1");
static_assert(boost::int256::rotl(x, -256) == x, "rotl by -256");

} // namespace

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

int main()
{
    return 0;
}
