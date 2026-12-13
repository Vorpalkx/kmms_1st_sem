#include "sort.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

const int INSERTION_THRESHOLD = 16;

void biv::bubble_sort_classic(int* arr, const int size) {
  for (int i = 0; i < size - 1; i++) {
    for (int j = 0; j < size - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        std::swap(arr[j], arr[j + 1]);
      }
    }
  }
}

void biv::bubble_sort_early_exit(int* arr, const int size) {
  bool is_swapped;
  int i = 0;
  do {
    is_swapped = false;
    for (int j = 0; j < size - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        std::swap(arr[j], arr[j + 1]);
        is_swapped = true;
      }
    }
    i++;
  } while (is_swapped);
}

void biv::bubble_sort_early_exit_opt(int* arr, const int size) {
  bool is_swapped;
  int end = size - 1;
  do {
    int temp = 0;
    is_swapped = false;
    for (int j = 0; j < end; j++) {
      if (arr[j] > arr[j + 1]) {
        std::swap(arr[j], arr[j + 1]);
        is_swapped = true;
        temp = j + 1;
      }
    }
    end = temp;
  } while (is_swapped);
}

void biv::shaker_sort(int* arr, const int size) {
  int begin = 0;
  int end = size - 1;
  bool is_swapped = true;

  while (is_swapped) {
    is_swapped = false;
    for (int i = begin; i < end; i++) {
      if (arr[i] > arr[i + 1]) {
        std::swap(arr[i], arr[i + 1]);
        is_swapped = true;
      }
    }
    end--;

    if (!is_swapped) break;

    is_swapped = false;
    for (int i = end; i > begin; i--) {
      if (arr[i] < arr[i - 1]) {
        std::swap(arr[i], arr[i - 1]);
        is_swapped = true;
      }
    }
    begin++;
  }
}

void biv::shaker_sort_opt(int* arr, const int size) {
  int begin = 0;
  int end = size - 1;
  bool is_swapped = true;

  while (is_swapped) {
    is_swapped = false;
    int temp;
    for (int i = begin; i < end; i++) {
      if (arr[i] > arr[i + 1]) {
        std::swap(arr[i], arr[i + 1]);
        is_swapped = true;
        temp = i + 1;
      }
    }

    if (!is_swapped) break;

    end = temp;

    is_swapped = false;
    for (int i = end; i > begin; i--) {
      if (arr[i] < arr[i - 1]) {
        std::swap(arr[i], arr[i - 1]);
        is_swapped = true;
        temp = i - 1;
      }
    }
    begin = temp;
  }
}

void biv::odd_even_sort(int* arr, const int size) {
  bool is_swapped;
  do {
    is_swapped = false;
    for (int j = 0; j < size - 1; j += 2) {
      if (arr[j] > arr[j + 1]) {
        std::swap(arr[j], arr[j + 1]);
        is_swapped = true;
      }
    }
    for (int j = 1; j < size - 1; j += 2) {
      if (arr[j] > arr[j + 1]) {
        std::swap(arr[j], arr[j + 1]);
        is_swapped = true;
      }
    }
  } while (is_swapped);
}

void biv::comb_sort(int* arr, const int size) {
  if (size < 2) return;

  double factor = 1.25;
  int step = size - 1;

  bool is_swapped = true;

  while (step > 1 || is_swapped) {
    is_swapped = false;
    for (int i = 0; i + step < size; i++) {
      if (arr[i] > arr[i + step]) {
        std::swap(arr[i], arr[i + step]);
        is_swapped = true;
      }
    }

    if (step > 1) {
      step /= factor;
      is_swapped = true;
    }
  }
}

void biv::selection_sort(int* arr, const int size) {
  for (int i = 0; i < size - 1; i++) {
    int min = i;
    for (int j = i + 1; j < size; j++) {
      if (arr[j] < arr[min]) {
        min = j;
      }
    }
    if (min != i) {
      int t = arr[i];
      arr[i] = arr[min];
      arr[min] = t;
    }
  }
}

void biv::insert_sort(int* arr, const int size) {
  for (int i = 1; i < size; i ++) {
    int j = i;
    int x = arr[j];
    while (j > 0 && x < arr[j - 1]) {
      arr[j] = arr[j - 1];
      j--;
    }
    arr[j] = x;
  }
}

void biv::insert_sort_opt(int* arr, const int size) {
  for (int i = 1; i < size; i ++) {
    int x = arr[i];

    int begin = 0;
    int end = i - 1;
    while (begin < end) {
      int mid = begin + (end - begin) / 2;
      if (x < arr[mid]) {
        end = mid;
      } else {
        begin = mid + 1;
      }
    }
    if (x < arr[begin]) {
      for (int j = i; j > begin; j--) {
        arr[j] = arr[j - 1];
      }
      arr[begin] = x;
    }
  }
}

void biv::shell_sort(int* arr, const int size) {
  int step = size / 2;
  while (step > 0) {
    for (int i = step; i < size; i++) {
      int j = i;
      int x = arr[j];
      while (j >= step && x < arr[j - step]) {
        arr[j] = arr[j - step];
        j -= step;
      }
      arr[j] = x;
    }
    step /= 2;
  }
}

namespace {
  void quick_sort_range(int* arr, int begin, int end) {
    if (begin >= end) return;

    int mid = begin + (end - begin) / 2;
    if (arr[mid] < arr[begin])  std::swap(arr[begin], arr[mid]);
    if (arr[end] < arr[begin]) std::swap(arr[begin], arr[end]);
    if (arr[end] < arr[mid]) std::swap(arr[mid], arr[end]);
    int pivot = arr[mid];

    int i = begin, j = end;
    while(i <= j) {
      while (arr[i] < pivot) i++;
      while (arr[j] > pivot) j--;
      if (i <= j) std::swap(arr[i++], arr[j--]);
    }

  quick_sort_range(arr, begin, j);
  quick_sort_range(arr, i, end);
  }
}

void biv::quick_sort(int* arr, const int size) {
  if (size < 2) return;
  quick_sort_range(arr, 0, size - 1);
}

namespace {
  void merge_ranges(
      int* arr,
      int* buffer,
      const int begin,
      const int mid,
      const int end
  ) {
    int i = begin;
    int j = mid + 1;
    int k = begin;

    while (i <= mid && j <= end) {
      if (arr[i] < arr[j]) {
        buffer[k++] = arr[i++];
      } else {
        buffer[k++] = arr[j++];
      }
    }

    while (i <= mid) {
      buffer[k++] = arr[i++];
    }
    while (j <= end) {
      buffer[k++] = arr[j++];
    }

    for (int index = begin; index <= end; ++index) {
      arr[index] = buffer[index];
    }
  }

  void merge_sort_range(
      int* arr,
      int* buffer,
      const int begin,
      const int end
  ) {
    if (begin >= end) return;

    const int mid = begin + (end - begin) / 2;

    merge_sort_range(arr, buffer, begin, mid);
    merge_sort_range(arr, buffer, mid + 1, end);

    merge_ranges(arr, buffer, begin, mid, end);
  }
}

void biv::merge_sort(int* arr, const int size) {
  if (size < 2) return;

  int* buffer = new int [size];
  merge_sort_range(arr, buffer, 0, size - 1);
  delete[] buffer;
}

namespace {
  void heapify(int* arr, const int size, const int current_root) {
    int max = current_root;
    int left = 2 * current_root + 1;
    int right = 2 * current_root + 2;

    if (left < size && arr[left] > arr[max]) {
      max = left;
    }

    if (right < size && arr[right] > arr[max]) {
      max = right;
    }

    if (max != current_root) {
      std::swap(arr[current_root], arr[max]);
      heapify(arr, size, max);
    }
  }
}

void biv::heap_sort(int* arr, const int size) {
  for (int i = size / 2 - 1; i >= 0; i--) {
    heapify(arr, size, i);
  }

  for (int i = size - 1; i >= 0; i--) {
    std::swap(arr[0], arr[i]);
    heapify(arr, i, 0);
  }
}

namespace {
  void insertion_sort(int* arr, int low, int high) {
      for (int i = low + 1; i <= high; i++) {
          int key = arr[i];
          int j = i - 1;
          while (j >= low && arr[j] > key) {
              arr[j + 1] = arr[j];
              j--;
          }
          arr[j + 1] = key;
      }
  }

  void intro_heapify(int* arr, int n, int root, int offset) {
      int largest = root;
      int left  = 2 * root + 1;
      int right = 2 * root + 2;

      if (left < n && arr[offset + left] > arr[offset + largest]) {
          largest = left;
      }
      if (right < n && arr[offset + right] > arr[offset + largest]) {
          largest = right;
      }

      if (largest != root) {
          std::swap(arr[offset + root], arr[offset + largest]);
          intro_heapify(arr, n, largest, offset);
      }
  }

  void heapsort(int* arr, int low, int high) {
      int n = high - low + 1;

      for (int i = n / 2 - 1; i >= 0; i--) {
          intro_heapify(arr, n, i, low);
      }

      for (int i = n - 1; i > 0; i--) {
          std::swap(arr[low], arr[low + i]);
          intro_heapify(arr, i, 0, low);
      }
  }

  void IntroSort_rec(int* arr, int low, int high, int depth) {
      if (low >= high) return;
      int size = high - low + 1;

      if (size <= INSERTION_THRESHOLD) {
          insertion_sort(arr, low, high);
          return;
      }

      if (depth == 0) {
          heapsort(arr, low, high);
          return;
      }

      int mid = low + (high - low) / 2;
      if (arr[mid] < arr[low])  std::swap(arr[low], arr[mid]);
      if (arr[high] < arr[low]) std::swap(arr[low], arr[high]);
      if (arr[high] < arr[mid]) std::swap(arr[mid], arr[high]);
      int pivot = arr[mid];

      int i = low, j = high;
      while (i <= j) {
          while (arr[i] < pivot) i++;
          while (arr[j] > pivot) j--;
          if (i <= j) std::swap(arr[i++], arr[j--]);
      }

      IntroSort_rec(arr, low, j, depth - 1);
      IntroSort_rec(arr, i, high, depth - 1);
  }
}

void biv::intro_sort (int* arr, int size) {
  if (size <= 1) return;

  int max_depth = 2 * floor(log2(size));
  IntroSort_rec(arr, 0, size - 1, max_depth);
}

namespace {
  int digit(int num, int d) {
      return (num / static_cast<int>(std::pow(10, d))) % 10;
  }

  void msd_post_sort(int* arr, int beg, int end, int d) {
      if (end - beg + 1 <= 1 || d < 0) return;

      // k - количество цифр 0..9
      const int k = 10;
      int* count = new int[k + 1];
      for (int i = 0; i < k + 1; i++) {
          count[i] = 0;
      }

      // 1. Подсчёт частот
      for (int i = beg; i <= end; i++) {
          int dig = digit(arr[i], d);
          count[dig + 1]++;
      }

      // 2. Префиксные суммы → начальные позиции карманов
      for (int i = 0; i < k; i++) {
          count[i + 1] += count[i];
      }

      // 3. Распределение во временный массив
      int* arr_copy = new int[end - beg + 1];
      for (int i = beg; i <= end; i++) {
          int dig = digit(arr[i], d);
          arr_copy[count[dig]++] = arr[i];
      }

      // 4. Копирование обратно
      for (int i = 0; i < (end - beg + 1); i++) {
          arr[beg + i] = arr_copy[i];
      }

      int start = beg;
      for (int i = 0; i < k; i++) {
          int bucket_end = beg + count[i] - 1;
          msd_post_sort(arr, start, bucket_end, d - 1);
          start = bucket_end + 1;
      }

      delete[] count;
      delete[] arr_copy;
  }

  void lsd_post_sort(int* arr, const int size, const int k, const int max_digits) {
      int* arr_copy = new int[size];

      for (int d = 0; d < max_digits; d++) {
          int* count = new int[k + 1];
          for (int i = 0; i < k + 1; i++) {
              count[i] = 0;
          }

          for (int i = 0; i < size; i++) {
              count[digit(arr[i], d) + 1]++;
          }

          for (int i = 0; i < k; i++) {
              count[i + 1] += count[i];
          }

          for (int i = 0; i < size; i++) {
              int dig = digit(arr[i], d);
              arr_copy[count[dig]++] = arr[i];
          }

          for (int i = 0; i < size; i++) {
              arr[i] = arr_copy[i];
          }

          delete[] count;
      }

      delete[] arr_copy;
  }
}

void biv::msd_sort(int* arr, const int size) {
  int max_val = 0;

  for (int i = 0; i < size; i++) {
      max_val = std::max(max_val, abs(arr[i]));
  }

  int max_digit = 0;
  while (max_val >= 10) {
      max_val /= 10;
      max_digit++;
  }
  msd_post_sort(arr, 0, size - 1, max_digit);
}

void biv::lsd_sort(int* arr, const int size) {
  int max_val = 0;

  for (int i = 0; i < size; i++) {
      max_val = std::max(max_val, abs(arr[i]));
  }

  int max_digit = 0;
  while (max_val >= 10) {
      max_val /= 10;
      max_digit++;
  }
  msd_post_sort(arr, size, 10, max_digit);
}
