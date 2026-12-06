//ELEMENTARY SORTS: BUBBLE, SELECTION, INSERTION
// All three are simple O(n^2) comparison sorts, In-Place (O(1) extra space), and Internal.
// Good for small arrays / teaching; too slow for large n compared to Quick Sort and Merge Sort.

#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}


//BUBBLE SORT:
// Repeatedly compare ADJACENT elements and swap them if they are in the wrong order.
// After each pass, the largest remaining element "bubbles up" to its final position at the end.
// Optimized version: if a whole pass makes no swap, the array is already sorted -> stop early.
// Time: Best O(n) (already sorted, with the swapped flag), Average/Worst O(n^2)
// Space: O(1). In-Place, Stable.

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {           // n-1 passes at most
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {   // last i elements are already in place
            if (arr[j] > arr[j + 1]) {          // strict ">" -> equal elements never swap -> STABLE
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (swapped == 0)                       // no swaps in this pass -> already sorted
            break;
    }
}


//SELECTION SORT:
// Divide the array into a sorted part (left) and an unsorted part (right).
// In each pass, SELECT the minimum of the unsorted part and swap it to the front of the unsorted part.
// Time: Best = Average = Worst = O(n^2)  (it always scans the whole unsorted part, even if sorted)
// Space: O(1). In-Place, Unstable.
// Plus point: at most n-1 swaps -> useful when writing/swapping is expensive.

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {       // find the minimum in arr[i..n-1]
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }
        if (minIndex != i)
            swap(&arr[i], &arr[minIndex]);      // this long-distance swap is what makes it UNSTABLE
    }
}


//INSERTION SORT:
// Like sorting playing cards in your hand: take the next element (key) and INSERT it
// into its correct place in the already-sorted left part, shifting bigger elements one step right.
// Time: Best O(n) (already sorted: no shifts), Average/Worst O(n^2) (reverse sorted: maximum shifts)
// Space: O(1). In-Place, Stable, Adaptive (fast on nearly sorted data), Online (can sort data as it arrives).

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {               // arr[0..i-1] is already sorted
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {        // strict ">" -> stop at equal elements -> STABLE
            arr[j + 1] = arr[j];                // shift bigger element one step right
            j--;
        }
        arr[j + 1] = key;                       // drop key into the gap
    }
}


int main() {
    int original[] = {64, 25, 12, 22, 11, 90, 5};
    int n = sizeof(original) / sizeof(original[0]);
    int arr[n];

    printf("Original array:  ");
    printArray(original, n);

    for (int i = 0; i < n; i++) arr[i] = original[i];   // fresh copy for each sort
    bubbleSort(arr, n);
    printf("Bubble sort:     ");
    printArray(arr, n);

    for (int i = 0; i < n; i++) arr[i] = original[i];
    selectionSort(arr, n);
    printf("Selection sort:  ");
    printArray(arr, n);

    for (int i = 0; i < n; i++) arr[i] = original[i];
    insertionSort(arr, n);
    printf("Insertion sort:  ");
    printArray(arr, n);

    return 0;
}


//ELEMENTARY SORTS - DRY RUNS (examiners love asking for pass-by-pass output):
//
// BUBBLE SORT on {5, 1, 4, 2, 8}:
//   Pass 1: (5,1) swap, (5,4) swap, (5,2) swap, (5,8) ok  -> {1, 4, 2, 5, 8}   8 is in place
//   Pass 2: (1,4) ok,   (4,2) swap, (4,5) ok              -> {1, 2, 4, 5, 8}   5 is in place
//   Pass 3: (1,2) ok,   (2,4) ok                          -> no swaps -> STOP early (swapped flag)
//
// SELECTION SORT on {64, 25, 12, 22, 11}:
//   i=0: min of whole array = 11, swap with 64            -> {11, 25, 12, 22, 64}
//   i=1: min of {25,12,22,64} = 12, swap with 25          -> {11, 12, 25, 22, 64}
//   i=2: min of {25,22,64} = 22, swap with 25             -> {11, 12, 22, 25, 64}
//   i=3: min of {25,64} = 25, already in place            -> {11, 12, 22, 25, 64}
//
// INSERTION SORT on {12, 11, 13, 5, 6}:
//   key=11: shift 12                     -> {11, 12, 13, 5, 6}
//   key=13: 12 < 13, no shift            -> {11, 12, 13, 5, 6}
//   key=5:  shift 13, 12, 11             -> {5, 11, 12, 13, 6}
//   key=6:  shift 13, 12, 11 (stop at 5) -> {5, 6, 11, 12, 13}
//
//
//ELEMENTARY SORTS - TIME COMPLEXITY ANALYSIS:
//
// BUBBLE SORT (worst case: reverse sorted):
//   pass 1 does (n-1) comparisons, pass 2 does (n-2), ..., last pass does 1:
//      T(n) = (n-1) + (n-2) + ... + 1 = n(n-1)/2  -> O(n^2)
//   Best case (already sorted): pass 1 does n-1 comparisons, 0 swaps -> flag stops it -> O(n).
//   (WITHOUT the swapped flag, bubble sort is O(n^2) even on a sorted array!)
//
// SELECTION SORT (every case):
//   i=0 scans n-1 elements, i=1 scans n-2, ..., always the full unsorted part:
//      comparisons = n(n-1)/2  -> O(n^2) in best, average AND worst case
//      swaps <= n-1            -> O(n)   (minimum number of swaps of all three)
//
// INSERTION SORT:
//   Worst case (reverse sorted): key i shifts past all i elements before it:
//      T(n) = 1 + 2 + ... + (n-1) = n(n-1)/2  -> O(n^2)
//   Best case (already sorted): each key does 1 comparison and 0 shifts:
//      T(n) = n-1  -> O(n)
//   Average case: each key shifts about half of the sorted part -> about n^2/4 -> O(n^2)
//
//
//ELEMENTARY SORTS - COMPARISON TABLE:
//
//   Parameter          | Bubble            | Selection          | Insertion
//   -------------------+-------------------+--------------------+--------------------------
//   Best case          | O(n) (with flag)  | O(n^2)             | O(n)
//   Average case       | O(n^2)            | O(n^2)             | O(n^2)
//   Worst case         | O(n^2)            | O(n^2)             | O(n^2)
//   Extra space        | O(1)              | O(1)               | O(1)
//   Stable?            | Yes               | No                 | Yes
//   Adaptive?          | Yes (with flag)   | No                 | Yes
//   Number of swaps    | O(n^2) worst      | O(n) at most n-1   | O(n^2) shifts worst
//   Best used when     | teaching / tiny n | swaps are costly   | small or nearly sorted data
//
//
// EXAMINER TRICK QUESTIONS:
//   Q: Which elementary sort is best for an almost sorted array?
//   A: Insertion Sort -> close to O(n), since each element shifts only a few places.
//
//   Q: Why is Selection Sort unstable? Give an example.
//   A: {4a, 4b, 1}: i=0 finds min 1 and swaps it with 4a -> {1, 4b, 4a}.
//      4a jumped behind 4b, so the original order of equal elements is lost.
//
//   Q: Which sort does the minimum number of swaps?
//   A: Selection Sort -> at most n-1 swaps (good when writing to memory is expensive, e.g. flash).
//
//   Q: Is Bubble Sort O(n) on a sorted array?
//   A: Only the OPTIMIZED version with the swapped flag. The basic version is always O(n^2).
//
//   Q: Why do real libraries use Insertion Sort inside Quick Sort / Merge Sort?
//   A: For tiny subarrays (around 10-20 elements) insertion sort has very low overhead,
//      so hybrid sorts (e.g. Timsort, Introsort) switch to it for small parts.
