#include "sort.hpp"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

struct Sort {
    const char* name;
    void (*function)(int*, int);
};

int main(int argc, char** argv) {
    const Sort sorts[] = {
        {"Classic bubble", biv::bubble_sort_classic},
        {"Bubble (no swaps)", biv::bubble_sort_no_swaped_opt},
        {"Bubble (last swap)", biv::bubble_sort_last_swap_opt},
        {"Shaker", biv::shaker_sort},
        {"Shaker (last swap)", biv::shaker_sort_last_swap_opt},
        {"Odd-even", biv::odd_even_sort},
        {"Comb", biv::comb_sort},
        {"Selection", biv::selection_sort},
        {"Insertion", biv::insertion_sort},
        {"Binary insertion", biv::binary_insertion_sort},
        {"Shell", biv::shell_sort},
        {"Quick (median of three)", biv::quick_sort},
        {"Merge", biv::merge_sort},
        {"Heap", biv::heap_sort},
        {"Introsort", biv::intro_sort},
        {"MSD", biv::msd_sort},
        {"LSD", biv::lsd_sort}
    };

    const int sizes[] = {10000, 100000};
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(-1000000, 1000000);
    std::vector<int> originals[2];
    std::vector<int> expected[2];

    for (int k = 0; k < 2; ++k) {
        originals[k].resize(sizes[k]);
        for (int& value : originals[k])
            value = distribution(generator);
        expected[k] = originals[k];
        std::sort(expected[k].begin(), expected[k].end());
    }

    const char* filename = argc > 1 ? argv[1] : "Results.md";
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Cannot open " << filename << '\n';
        return 1;
    }
    out << "# Sorting benchmark\n\n"
        << "Random int arrays, seed 42. Each algorithm receives the same input "
        << "for each size. One run per size; only sorting is timed. "
        << "Results checked against std::sort. Times in milliseconds.\n\n"
        << "| Algorithm | 10 000 (ms) | 100 000 (ms) |\n"
        << "|---|---:|---:|\n";
    out << std::fixed << std::setprecision(3);

    for (const Sort& sort : sorts) {
        out << "| " << sort.name;
        std::cout << sort.name << ": " << std::flush;
        for (int k = 0; k < 2; ++k) {
            std::vector<int> copy = originals[k];
            auto start = std::chrono::steady_clock::now();
            sort.function(copy.data(), sizes[k]);
            auto finish = std::chrono::steady_clock::now();

            if (copy != expected[k]) {
                std::cerr << "\nIncorrect result: " << sort.name << '\n';
                return 1;
            }
            double ms = std::chrono::duration<double, std::milli>(finish - start).count();
            out << " | " << ms;
            std::cout << ms << " ms  " << std::flush;
        }
        out << " |\n" << std::flush;
        std::cout << '\n';
    }
    std::cout << "Saved to " << filename << '\n';
}
