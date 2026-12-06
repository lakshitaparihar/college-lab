//A sorting algorithm is Stable if two elements with equal values appear in the sorted output in the exact same relative order as they were in the original input.
//stable sorts: Bubble Sort, Insertion Sort, Merge Sort, Counting Sort.
//unstable sorts: quick Sort, Selection Sort, Heap Sort.
//In-Place: An algorithm that sorts the array by modifying it directly, requiring extra memory (e.g., Bubble, Selection, Insertion, Quick, Heap).
// Out-of-Place: Requires significant extra memory proportional to the input size to hold copies of the data (e.g., Merge Sort).
// Internal Sorting: All data fits entirely in the computer's RAM (e.g., all standard sorting algorithms on moderate-sized arrays).
// External Sorting: The dataset is too massive to fit in RAM (e.g., a 100 GB database on a computer with 8 GB RAM). The algorithm chunks data on the hard drive using disk reads/writes (e.g., External Merge Sort / Multi-way Merge).


//QUICK SORT:
// Divide and conquer: pick a pivot, put it at its correct sorted position (partition),
// so that everything smaller is on its left and everything greater is on its right,
// then recursively sort the left and right parts.
// Time: Best/Average O(n log n), Worst O(n^2) (when pivot is always smallest/largest, e.g. already sorted array)
// Space: O(log n) average recursion stack, O(n) worst. In-place, Unstable.

#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Lomuto partition: last element is the pivot.
// Returns the final index of the pivot.
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;              // i marks the end of the "smaller than pivot" region

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]); // place pivot right after the smaller elements
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);   // sort left of pivot
        quickSort(arr, p + 1, high);  // sort right of pivot
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    printf("Sorted array:   ");
    printArray(arr, n);
    return 0;
}

//QUICK SORT - TIME COMPLEXITY ANALYSIS:
//
// Each call to partition() on a part of size n does about n comparisons -> O(n) work.
// So the total time depends ONLY on how evenly the pivot splits the array.
//
// A. BEST CASE: pivot always lands in the middle, splitting the array into two equal halves of size n/2.
//
//      T(n) = 2T(n/2) + O(n)
//             |          |
//             |          +-- partitioning the current array (one pass)
//             +-- two recursive calls, each on half the array
//
//    Master Theorem: T(n) = aT(n/b) + O(n^k), here a = 2, b = 2, k = 1
//      log_b(a) = log_2(2) = 1 = k  -> Case 2  -> T(n) = O(n^k * log n)
//
//      T(n) = O(n log n)
//
//    Intuition (recursion tree):
//      level 0:  n                       -> n work
//      level 1:  n/2 + n/2               -> n work
//      level 2:  n/4 + n/4 + n/4 + n/4   -> n work
//      ...
//      The size halves each level, so there are log n levels, each doing n work -> n * log n.
//
// B. WORST CASE: pivot is always the smallest or largest element.
//    This happens when the array is ALREADY SORTED (or reverse sorted) and we pick
//    the first or last element as the pivot (like our Lomuto code, which picks arr[high]).
//
//    One side gets 0 elements, the other gets (n-1) elements:
//
//      T(n) = T(n-1) + T(0) + O(n)  =  T(n-1) + n
//
//    Repeated substitution:
//      T(n) = n + T(n-1)
//           = n + (n-1) + T(n-2)
//           = n + (n-1) + (n-2) + T(n-3)
//           ...
//           = n + (n-1) + (n-2) + ... + 2 + 1
//           = n(n+1)/2                         (sum of first n natural numbers)
//
//      T(n) = O(n^2)
//
//    Intuition: the problem shrinks by only ONE element per call instead of halving,
//    so there are n levels of recursion instead of log n. The recursion stack
//    also goes n deep, so space becomes O(n) instead of O(log n).
//
//    Example with our code on {1, 2, 3, 4, 5} (pivot = last element):
//      pivot 5 -> left {1,2,3,4}, right {}      (4 comparisons)
//      pivot 4 -> left {1,2,3},   right {}      (3 comparisons)
//      pivot 3 -> left {1,2},     right {}      (2 comparisons)
//      pivot 2 -> left {1},       right {}      (1 comparison)
//      total = 4+3+2+1 = 10 = n(n-1)/2  -> O(n^2)
//
// C. AVERAGE CASE: on random input the splits are "reasonably" balanced (even a 1:9 split
//    still gives log depth), so T(n) = O(n log n).
//
// EXAMINER TRICK QUESTION:
//   Q: Does Quick Sort run in O(n log n) on an already sorted array?
//   A: NO. If the first or last element is the pivot, a sorted array gives the WORST case, O(n^2).
//      (Compare: Insertion Sort is at its BEST, O(n), on a sorted array.)
//
//   Fixes to avoid the worst case:
//     - Randomized pivot: pick a random index as pivot, swap it to the end, then partition.
//     - Median-of-three: use the median of arr[low], arr[mid], arr[high] as the pivot.
//   These make O(n^2) very unlikely, but the worst case is still technically O(n^2).
//  How do engineers fix the Worst Case?
// 1. Randomized Quick Sort: Choose a pivot index randomly using rand(). This guarantees the worst case is practically impossible in real workloads.
// 2. Median-of-Three: Pick the median of arr[low], arr[mid], and arr[high] as the pivot.


// quick sort unstable because of long distance swaps that occuur which can disturb the order of dupe elements.