#include "sort.hpp"
#include "test_helpers.hpp"

TEST(Equal, without_equal_elemens) {
    check_sort(biv::bubble_sort_classic, {1, 8, 2, 5, 3, 11},
               {1, 2, 3, 5, 8, 11});
}

TEST(Equal, repeated_and_negative_elements) {
    check_sort(biv::bubble_sort_classic, {5, -2, 5, 0, -2, 1},
               {-2, -2, 0, 1, 5, 5});
}

TEST(Equal, boundary_cases) {
    check_boundaries(biv::bubble_sort_classic);
}
