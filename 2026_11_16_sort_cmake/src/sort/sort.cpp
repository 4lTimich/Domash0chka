#include "sort.hpp"

#include <algorithm>
#include <limits>
#include <type_traits>
#include <vector>

using std::swap;

void biv::bubble_sort_classic(int* arr, const int size) {
    for (int right = size - 1; right > 0; --right) {
        for (int j = 0; j < right; ++j) {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

void biv::bubble_sort_no_swaped_opt(int* arr, const int size) {
    for (int right = size - 1; right > 0; --right) {
        bool swapped = false;
        for (int j = 0; j < right; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

void biv::bubble_sort_last_swap_opt(int* arr, const int size) {
    int right = size - 1;
    while (right > 0) {
        int last = 0;
        for (int j = 0; j < right; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                last = j;
            }
        }
        right = last;
    }
}

void biv::shaker_sort(int* arr, const int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        bool swapped = false;
        for (int j = left; j < right; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped)
            break;
        --right;
        swapped = false;
        for (int j = right; j > left; --j) {
            if (arr[j - 1] > arr[j]) {
                swap(arr[j - 1], arr[j]);
                swapped = true;
            }
        }
        if (!swapped)
            break;
        ++left;
    }
}

void biv::shaker_sort_last_swap_opt(int* arr, const int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        int last = left;
        for (int j = left; j < right; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                last = j;
            }
        }
        right = last;
        if (left >= right)
            break;

        bool swapped = false;
        for (int j = right; j > left; --j) {
            if (arr[j - 1] > arr[j]) {
                swap(arr[j - 1], arr[j]);
                swapped = true;
            }
        }
        if (!swapped)
            break;
        ++left;
    }
}

void biv::odd_even_sort(int* arr, const int size) {
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int j = 0; j < size - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        for (int j = 1; j < size - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
    }
}

void biv::comb_sort(int* arr, const int size) {
    if (size < 2)
        return;
    int gap = size;
    bool swapped = true;
    while (gap > 1 || swapped) {
        gap = std::max(1, static_cast<int>(gap / 1.3));
        swapped = false;
        for (int j = 0; j < size - gap; ++j) {
            if (arr[j] > arr[j + gap]) {
                swap(arr[j], arr[j + gap]);
                swapped = true;
            }
        }
    }
}

void biv::selection_sort(int* arr, const int size) {
    for (int i = 0; i < size - 1; ++i) {
        int min_index = i;
        for (int j = i + 1; j < size; ++j) {
            if (arr[j] < arr[min_index])
                min_index = j;
        }
        if (min_index != i)
            swap(arr[i], arr[min_index]);
    }
}

void biv::insertion_sort(int* arr, const int size) {
    for (int i = 1; i < size; ++i) {
        int value = arr[i];
        int j = i;
        while (j > 0 && arr[j - 1] > value) {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = value;
    }
}

void biv::binary_insertion_sort(int* arr, const int size) {
    for (int i = 1; i < size; ++i) {
        int value = arr[i];
        int left = 0;
        int right = i;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] <= value)
                left = mid + 1;
            else
                right = mid;
        }
        for (int j = i; j > left; --j)
            arr[j] = arr[j - 1];
        arr[left] = value;
    }
}

void biv::shell_sort(int* arr, const int size) {
    for (int gap = size / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < size; ++i) {
            int value = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > value) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = value;
        }
    }
}

namespace {
    int median_of_three(int a, int b, int c) {
        if (a > b) swap(a, b);
        if (b > c) swap(b, c);
        if (a > b) swap(a, b);
        return b;
    }

    int partition(int* arr, int left, int right) {
        int pivot = median_of_three(arr[left],
                                    arr[left + (right - left - 1) / 2],
                                    arr[right - 1]);
        int i = left - 1;
        int j = right;
        while (true) {
            do { ++i; } while (arr[i] < pivot);
            do { --j; } while (arr[j] > pivot);
            if (i >= j)
                return j + 1;
            swap(arr[i], arr[j]);
        }
    }

    void quick_sort_impl(int* arr, int left, int right) {
        while (right - left > 1) {
            int mid = partition(arr, left, right);
            if (mid - left < right - mid) {
                quick_sort_impl(arr, left, mid);
                left = mid;
            } else {
                quick_sort_impl(arr, mid, right);
                right = mid;
            }
        }
    }

    void merge_sort_impl(int* arr, int* buffer, int left, int right) {
        if (right - left < 2)
            return;
        int mid = left + (right - left) / 2;
        merge_sort_impl(arr, buffer, left, mid);
        merge_sort_impl(arr, buffer, mid, right);

        int i = left;
        int j = mid;
        int k = left;
        while (i < mid && j < right) {
            if (arr[i] <= arr[j])
                buffer[k++] = arr[i++];
            else
                buffer[k++] = arr[j++];
        }
        while (i < mid) buffer[k++] = arr[i++];
        while (j < right) buffer[k++] = arr[j++];
        for (k = left; k < right; ++k)
            arr[k] = buffer[k];
    }

    void sift_down(int* arr, int size, int root) {
        while (root < size / 2) {
            int child = 2 * root + 1;
            if (child + 1 < size && arr[child + 1] > arr[child])
                ++child;
            if (arr[root] >= arr[child])
                break;
            swap(arr[root], arr[child]);
            root = child;
        }
    }

    void intro_sort_impl(int* arr, int left, int right, int depth) {
        while (right - left > 16) {
            if (depth == 0) {
                biv::heap_sort(arr + left, right - left);
                return;
            }
            --depth;
            int mid = partition(arr, left, right);
            if (mid - left < right - mid) {
                intro_sort_impl(arr, left, mid, depth);
                left = mid;
            } else {
                intro_sort_impl(arr, mid, right, depth);
                right = mid;
            }
        }
        biv::insertion_sort(arr + left, right - left);
    }

    using UInt = std::make_unsigned_t<int>;
    constexpr int bit_count = std::numeric_limits<UInt>::digits;

    UInt key(int value) {
        return static_cast<UInt>(value) ^ (UInt{1} << (bit_count - 1));
    }

    void msd_sort_impl(int* arr, int left, int right, int bit) {
        if (right - left < 2 || bit < 0)
            return;
        UInt mask = UInt{1} << bit;
        int i = left;
        int j = right - 1;
        while (i <= j) {
            while (i <= j && (key(arr[i]) & mask) == 0) ++i;
            while (i <= j && (key(arr[j]) & mask) != 0) --j;
            if (i < j) {
                swap(arr[i], arr[j]);
                ++i;
                --j;
            }
        }
        msd_sort_impl(arr, left, i, bit - 1);
        msd_sort_impl(arr, i, right, bit - 1);
    }
}

void biv::quick_sort(int* arr, const int size) {
    if (size > 1)
        quick_sort_impl(arr, 0, size);
}

void biv::merge_sort(int* arr, const int size) {
    if (size < 2)
        return;
    std::vector<int> buffer(size);
    merge_sort_impl(arr, buffer.data(), 0, size);
}

void biv::heap_sort(int* arr, const int size) {
    for (int i = size / 2; i > 0; --i)
        sift_down(arr, size, i - 1);
    for (int end = size - 1; end > 0; --end) {
        swap(arr[0], arr[end]);
        sift_down(arr, end, 0);
    }
}

void biv::intro_sort(int* arr, const int size) {
    if (size < 2)
        return;
    int depth = 0;
    for (int n = size; n > 1; n /= 2)
        ++depth;
    intro_sort_impl(arr, 0, size, 2 * depth);
}

void biv::msd_sort(int* arr, const int size) {
    if (size > 1)
        msd_sort_impl(arr, 0, size, bit_count - 1);
}

void biv::lsd_sort(int* arr, const int size) {
    if (size < 2)
        return;
    std::vector<int> buffer(size);
    for (int shift = 0; shift < bit_count; shift += 8) {
        int counts[256] = {};
        for (int i = 0; i < size; ++i) {
            unsigned digit = (key(arr[i]) >> shift) & 255u;
            ++counts[digit];
        }
        int position[256];
        position[0] = 0;
        for (int digit = 1; digit < 256; ++digit)
            position[digit] = position[digit - 1] + counts[digit - 1];
        for (int i = 0; i < size; ++i) {
            unsigned digit = (key(arr[i]) >> shift) & 255u;
            buffer[position[digit]++] = arr[i];
        }
        for (int i = 0; i < size; ++i)
            arr[i] = buffer[i];
    }
}
