#pragma once

#include <gtest/gtest.h>
#include <algorithm>
#include <limits>
#include <vector>

using SortFunction = void (*)(int*, int);

inline void check_sort(SortFunction sort, std::vector<int> actual,
                       const std::vector<int>& expected) {
    sort(actual.data(), static_cast<int>(actual.size()));
    ASSERT_EQ(expected, actual);
}

inline void check_boundaries(SortFunction sort) {
    check_sort(sort, {}, {});
    check_sort(sort, {7}, {7});
    check_sort(sort, {1, 2, 3, 4}, {1, 2, 3, 4});
    check_sort(sort, {4, 3, 2, 1}, {1, 2, 3, 4});
    const int low = std::numeric_limits<int>::min();
    const int high = std::numeric_limits<int>::max();
    check_sort(sort, {high, 0, low, high, -1}, {low, -1, 0, high, high});

    std::vector<int> larger;
    for (int i = 0; i < 128; ++i)
        larger.push_back((i * 37) % 41 - 20);
    std::vector<int> expected = larger;
    std::sort(expected.begin(), expected.end());
    check_sort(sort, larger, expected);
    check_sort(sort, std::vector<int>(32, 5), std::vector<int>(32, 5));
}
