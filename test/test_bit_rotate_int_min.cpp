// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// rotl and rotr are defined for every int count, as std::rotl and std::rotr are.
// The count INT_MIN is a multiple of 256, so the rotation is the identity.
// Negating INT_MIN in int overflows, so the negation must happen in unsigned.

#include <boost/int256.hpp>
#include <boost/core/lightweight_test.hpp>
#include <climits>
#include <cstddef>
#include <cstdint>

using boost::int256::uint256;

// Left rotation by a count already reduced to [0, 256)
static uint256 reference_rotl(const uint256& x, const unsigned k)
{
    return k == 0U ? x : (x << k) | (x >> (256U - k));
}

static uint256 make_value()
{
    return uint256{UINT64_C(0x0123456789abcdef), UINT64_C(0xfedcba9876543210),
                   UINT64_C(0x0f1e2d3c4b5a6978), UINT64_C(0x8796a5b4c3d2e1f0)};
}

// The counts are read through a volatile so they are not compile time constants
static void test_modular_counts()
{
    const int counts[]
    {
        INT_MIN, INT_MIN + 1, INT_MIN + 5, INT_MIN + 127, INT_MIN + 128, INT_MIN + 255, INT_MIN + 256,
        -513, -257, -256, -255, -129, -128, -5, -1, 0, 1, 5, 127, 128, 255, 256, 257, 513,
        INT_MAX - 256, INT_MAX - 1, INT_MAX
    };

    const auto x {make_value()};

    for (std::size_t i {}; i < sizeof(counts) / sizeof(counts[0]); ++i)
    {
        volatile int vs {counts[i]};
        const int s {vs};

        // Reduce the count modulo 256 in a wide signed type
        const auto k {static_cast<unsigned>((static_cast<long long>(s) % 256 + 256) % 256)};

        BOOST_TEST(boost::int256::rotl(x, s) == reference_rotl(x, k));
        BOOST_TEST(boost::int256::rotr(x, s) == reference_rotl(x, (256U - k) % 256U));
    }
}

static void test_int_min()
{
    volatile int vmin {INT_MIN};
    const int imin {vmin};

    const auto x {make_value()};

    BOOST_TEST(boost::int256::rotl(x, imin) == x);
    BOOST_TEST(boost::int256::rotr(x, imin) == x);

    // INT_MIN + 1 is a rotation by 1
    const uint256 left_1 {UINT64_C(0x02468acf13579bdf), UINT64_C(0xfdb97530eca86420),
                          UINT64_C(0x1e3c5a7896b4d2f1), UINT64_C(0x0f2d4b6987a5c3e0)};
    const uint256 right_1 {UINT64_C(0x0091a2b3c4d5e6f7), UINT64_C(0xff6e5d4c3b2a1908),
                           UINT64_C(0x078f169e25ad34bc), UINT64_C(0x43cb52da61e970f8)};

    BOOST_TEST(boost::int256::rotl(x, imin + 1) == left_1);
    BOOST_TEST(boost::int256::rotr(x, imin + 1) == right_1);
}

int main()
{
    test_int_min();
    test_modular_counts();

    return boost::report_errors();
}
