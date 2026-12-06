//MERGE SORT:
// Divide and conquer: split the array into two halves, recursively sort each half,
// then MERGE the two sorted halves into one sorted array.
// (Quick Sort does the hard work while DIVIDING (partition); Merge Sort does it while COMBINING (merge).)
// Time: Best = Average = Worst = O(n log n)  (always splits exactly in half, no matter the input)
// Space: O(n) extra for the temporary arrays + O(log n) recursion stack -> Out-of-Place, Stable.

#include <stdio.h>

// Merges two sorted parts: arr[left..mid] and arr[mid+1..right]
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;      // size of left half
    int n2 = right - mid;         // size of right half

    int L[n1], R[n2];             // temporary arrays (this is the O(n) extra space)

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;   // i -> L, j -> R, k -> position in arr

    // pick the smaller front element each time
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {       // "<=" keeps equal elements in original order -> STABLE
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // copy whatever is left (only one of these loops will actually run)
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;   // same as (left+right)/2 but avoids int overflow
        mergeSort(arr, left, mid);             // sort left half
        mergeSort(arr, mid + 1, right);        // sort right half
        merge(arr, left, mid, right);          // combine the two sorted halves
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    printArray(arr, n);

    mergeSort(arr, 0, n - 1);

    printf("Sorted array:   ");
    printArray(arr, n);
    return 0;
}


//MERGE SORT - TIME COMPLEXITY ANALYSIS:
//
// merge() on a part of size n looks at each element once -> O(n) work.
// mergeSort() ALWAYS splits at the middle, regardless of the input values,
// so best, average and worst case all have the same recurrence:
//
//      T(n) = 2T(n/2) + O(n)
//             |          |
//             |          +-- merging the two sorted halves
//             +-- two recursive calls, each on half the array
//
//    Master Theorem: a = 2, b = 2, k = 1
//      log_2(2) = 1 = k  -> Case 2  -> T(n) = O(n log n)
//
//    Recursion tree for {38, 27, 43, 3, 9, 82, 10}:
//
//      DIVIDE:              [38 27 43 3 9 82 10]              level 0
//                         /                     \             (split)
//                 [38 27 43 3]               [9 82 10]        level 1
//                  /       \                 /       \        (split)
//              [38 27]   [43 3]          [9 82]     [10]      level 2
//              /    \    /    \          /    \               (split)
//            [38]  [27] [43]  [3]      [9]   [82]             level 3
//
//      MERGE (bottom-up):
//              [27 38]   [3 43]          [9 82]     [10]      level 2
//                 [3 27 38 43]               [9 10 82]        level 1
//                       [3 9 10 27 38 43 82]                  level 0
//
//    log n levels, each level merges n elements in total -> n * log n.
//
// SPACE: O(n) for the temporary arrays L and R + O(log n) recursion stack = O(n).
//
// EXAMINER TRICK QUESTIONS:
//   Q: Does Merge Sort run in O(n log n) on an already sorted array?
//   A: YES. Unlike Quick Sort, the split does not depend on the values, so it is ALWAYS O(n log n).
//
//   Q: Then why is Quick Sort often preferred in practice?
//   A: Quick Sort is in-place (no O(n) extra array) and has better cache behaviour,
//      so it is usually faster on arrays in RAM even though its worst case is O(n^2).
//
//   Q: Why is Merge Sort used for External Sorting and for linked lists?
//   A: It only reads the data sequentially (front to back while merging), which suits
//      disk files and linked lists, where jumping to a random index is slow.
//
//   Q: Which line makes Merge Sort stable?
//   A: "if (L[i] <= R[j])". With "<", equal elements from the RIGHT half would be taken
//      first, which would break stability.
//
//
// CONCEPTUAL CHECK - ANSWERS:
//
//   Q1: Why is Merge Sort preferred over Quick Sort for sorting Singly Linked Lists?
//       (Think about memory allocation and indexing.)
//   A1: - No random access needed: Merge Sort only walks the list front to back.
//         The middle is found with slow/fast pointers in O(n) per level -> still O(n log n) total.
//       - No extra array needed: merging two sorted linked lists just changes the 'next'
//         pointers instead of copying into a helper array. So on a linked list Merge Sort
//         needs only O(1) extra space (plus the recursion stack), which removes its biggest
//         drawback on arrays (the O(n) helper array).
//       - Quick Sort is a poor fit: it depends on index-based swaps and good pivot choice
//         (random / median-of-three). Reaching a random index in a linked list costs O(n),
//         and the O(n^2) worst case is still possible.
//       One-line answer: Linked lists have no O(1) indexing. Merge Sort needs only sequential
//       access and merges by relinking pointers (no auxiliary array), while Quick Sort relies
//       on random access for partitioning and pivot selection.
//
//   Q2: An embedded device has only a few KB of free RAM and must sort an array of 5,000
//       numbers. Quick Sort or Merge Sort? Why?
//   A2: Quick Sort.
//       - Merge Sort needs an O(n) helper array: 5,000 ints * 4 bytes = about 20 KB,
//         which is more than the free RAM.
//       - Quick Sort is in-place: it only needs the recursion stack, about O(log n) on average
//         (around 13 levels for n = 5000).
//       - To protect against the O(n^2) worst case (and an O(n)-deep stack): use a random or
//         median-of-three pivot, and recurse on the SMALLER partition while looping on the
//         larger one. That keeps the stack at O(log n) even in the worst case.
//       Bonus: if you need GUARANTEED O(n log n) time AND O(1) extra space, Heap Sort is the
//       textbook answer.
//
//   Q3: Which single relational operator in "if (L[i] <= R[j])" guarantees that Merge Sort
//       remains stable?
//   A3: The "=" part of "<=". When L[i] == R[j], the element from the LEFT half (which came
//       earlier in the input) is placed first. With "<", ties would take R[j] first, so a
//       later duplicate would jump ahead of an earlier one -> stability breaks.
//
//   Correction for the Quick Sort vs Merge Sort table:
//       Quick Sort auxiliary space is O(log n) on AVERAGE, but O(n) in the WORST case
//       (unbalanced partitions make the recursion stack n deep), unless you use the
//       "recurse on the smaller side" trick. Write "O(log n) avg, O(n) worst" for full marks.
//