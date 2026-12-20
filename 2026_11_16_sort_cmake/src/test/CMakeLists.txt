set(SORT_TESTS
    test_bubble_sort_classic
    test_bubble_sort_no_swaped_opt
    test_bubble_sort_last_swap_opt
    test_shaker_sort
    test_shaker_sort_last_swap_opt
    test_odd_even_sort
    test_comb_sort
    test_selection_sort
    test_insertion_sort
    test_binary_insertion_sort
    test_shell_sort
    test_quick_sort
    test_merge_sort
    test_heap_sort
    test_intro_sort
    test_msd_sort
    test_lsd_sort
)

foreach(test_name IN LISTS SORT_TESTS)
    add_executable(${test_name} ${test_name}.cpp)
    target_link_libraries(${test_name} PRIVATE gtest_main ${SORT_LIB})
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
