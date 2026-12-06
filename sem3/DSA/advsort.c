//ADVANCED SORTS: SHELL, HEAP, COUNTING
// Shell Sort    -> an improved Insertion Sort (compares elements far apart first).
// Heap Sort     -> uses a Max-Heap (complete binary tree stored in an array). Guaranteed O(n log n), in-place.
// Counting Sort -> NOT comparison-based. Counts how many times each value occurs. O(n + k).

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


//SHELL SORT:
// Problem with Insertion Sort: an element can only move ONE step at a time, so a small
// element at the far end needs many shifts. Shell Sort fixes this:
// do insertion sort on elements that are "gap" apart, then keep reducing the gap
// (n/2, n/4, ..., 1). Large gaps move elements long distances quickly; the final
// gap = 1 pass is a normal insertion sort, but the array is almost sorted by then -> very fast.
// Time: depends on the gap sequence. With gaps n/2, n/4, ..., 1 (Shell's original):
//       Best O(n log n), Worst O(n^2). With Knuth's gaps (1, 4, 13, 40, ...): Worst O(n^1.5).
// Space: O(1). In-Place, Unstable.

void shellSort(int arr[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        // gapped insertion sort: same as insertion sort, but "1" is replaced by "gap"
        for (int i = gap; i < n; i++) {
            int key = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > key) {
                arr[j] = arr[j - gap];          // shift the bigger element 'gap' steps right
                j -= gap;
            }
            arr[j] = key;
        }
    }
}


//HEAP SORT:
// Max-Heap: a complete binary tree where every parent >= its children, so the MAXIMUM is at the root.
// Stored in an array: for index i -> left child = 2i+1, right child = 2i+2, parent = (i-1)/2.
// Steps:
//   1. Build a max-heap from the array.
//   2. Swap the root (maximum) with the last element -> the maximum is now in its final place.
//   3. Reduce the heap size by 1 and heapify the root to restore the heap.
//   4. Repeat until the heap has 1 element.
// Time: Best = Average = Worst = O(n log n)
// Space: O(1) (in-place). The recursive heapify below uses O(log n) stack; an iterative one is O(1). Unstable.

// Push arr[i] down until the subtree rooted at i is a max-heap.
// n = current heap size (elements from index n onward are already sorted and not part of the heap).
void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);               // the swapped-down element may break the heap below
    }
}

void heapSort(int arr[], int n) {
    // Step 1: build max-heap. Start from the last NON-LEAF node (n/2 - 1) and go up to the root.
    // (Nodes from n/2 to n-1 are leaves, and a single leaf is already a heap.)
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // Steps 2-4: repeatedly move the max to the end and shrink the heap
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);                 // max goes to its final position i
        heapify(arr, i, 0);                     // heap size is now i
    }
}


//COUNTING SORT:
// Works only on INTEGERS in a small known range 0..k (here k = max element).
// Instead of comparing, it COUNTS how many times each value appears, then uses those
// counts to place each element directly at its correct position.
// Steps:
//   1. count[v] = number of times v occurs.
//   2. Cumulative count: count[v] += count[v-1] -> count[v] = number of elements <= v
//      = (last position of v) + 1.
//   3. Go through the input from RIGHT to LEFT, put each element at position count[v]-1, decrement count[v].
//   4. Copy the output array back.
// Time: O(n + k)   (n = number of elements, k = range of values)
// Space: O(n + k)  (output array + count array) -> Out-of-Place, Stable.

void countingSort(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > max)
            max = arr[i];

    int count[max + 1];
    int output[n];

    for (int v = 0; v <= max; v++)
        count[v] = 0;

    for (int i = 0; i < n; i++)                 // step 1: count occurrences
        count[arr[i]]++;

    for (int v = 1; v <= max; v++)              // step 2: cumulative count
        count[v] += count[v - 1];

    for (int i = n - 1; i >= 0; i--) {          // step 3: RIGHT to LEFT -> keeps it STABLE
        output[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }

    for (int i = 0; i < n; i++)                 // step 4: copy back
        arr[i] = output[i];
}


int main() {
    int original[] = {23, 12, 1, 8, 34, 54, 2, 3, 12};
    int n = sizeof(original) / sizeof(original[0]);
    int arr[n];

    printf("Original array:  ");
    printArray(original, n);

    for (int i = 0; i < n; i++) arr[i] = original[i];   // fresh copy for each sort
    shellSort(arr, n);
    printf("Shell sort:      ");
    printArray(arr, n);

    for (int i = 0; i < n; i++) arr[i] = original[i];
    heapSort(arr, n);
    printf("Heap sort:       ");
    printArray(arr, n);

    for (int i = 0; i < n; i++) arr[i] = original[i];
    countingSort(arr, n);
    printf("Counting sort:   ");
    printArray(arr, n);

    return 0;
}


//ADVANCED SORTS - DRY RUNS:
//
// SHELL SORT on {23, 12, 1, 8, 34, 54, 2, 3}  (n = 8, gaps = 4, 2, 1):
//   gap 4: compare pairs 4 apart: (23,34) ok, (12,54) ok, (1,2) ok, (8,3) swap
//          -> {23, 12, 1, 3, 34, 54, 2, 8}
//   gap 2: sort even positions {23,1,34,2} -> {1,2,23,34}
//          sort odd positions  {12,3,54,8} -> {3,8,12,54}
//          -> {1, 3, 2, 8, 23, 12, 34, 54}          (almost sorted now!)
//   gap 1: normal insertion sort, only 2 shifts needed (2 past 3, 12 past 23)
//          -> {1, 2, 3, 8, 12, 23, 34, 54}
//
// HEAP SORT on {4, 10, 3, 5, 1}:
//   Build max-heap (start at i = n/2 - 1 = 1):
//     i=1: 10 vs children 5, 1  -> already largest      -> {4, 10, 3, 5, 1}
//     i=0: 4 vs children 10, 3  -> swap with 10          -> {10, 4, 3, 5, 1}
//          4 vs children 5, 1   -> swap with 5           -> {10, 5, 3, 4, 1}   max-heap ready
//
//          Tree view:        10          index 0
//                          /    \        (children of 0 = 1, 2)
//                         5     3        index 1, 2
//                        / \             (children of 1 = 3, 4)
//                       4   1            index 3, 4
//
//   Extract max:
//     swap 10 <-> 1, heapify size 4  -> {5, 4, 3, 1 | 10}
//     swap 5  <-> 1, heapify size 3  -> {4, 1, 3 | 5, 10}
//     swap 4  <-> 3, heapify size 2  -> {3, 1 | 4, 5, 10}
//     swap 3  <-> 1                  -> {1 | 3, 4, 5, 10}
//   Sorted: {1, 3, 4, 5, 10}
//
// COUNTING SORT on {4, 2, 2, 8, 3, 3, 1}  (max k = 8):
//   value:       0  1  2  3  4  5  6  7  8
//   count:       0  1  2  2  1  0  0  0  1
//   cumulative:  0  1  3  5  6  6  6  6  7
//   Place from RIGHT to LEFT:
//     1 -> pos 0,  3 -> pos 4,  3 -> pos 3,  8 -> pos 6,  2 -> pos 2,  2 -> pos 1,  4 -> pos 5
//   Output: {1, 2, 2, 3, 3, 4, 8}
//
//
//ADVANCED SORTS - TIME COMPLEXITY ANALYSIS:
//
// SHELL SORT:
//   Number of gap passes with n/2, n/4, ..., 1 = log n.
//   Best case (already sorted): each pass does about n comparisons, no shifts -> n * log n = O(n log n).
//   Worst case with Shell's n/2 gaps: O(n^2) (e.g. when odd and even positions never mix until gap 1).
//   Better gap sequences reduce the worst case: Knuth (3k+1) -> O(n^1.5).
//   Exact average complexity is still an open research problem -> examiners accept "about O(n^1.25) to O(n^1.5)".
//
// HEAP SORT:
//   heapify on a heap of size n: moves down at most the height of the tree = log n -> O(log n).
//   Build heap: looks like (n/2) * log n, but most nodes are near the bottom with very short
//               paths, so the exact total is O(n).   <-- famous trick question
//   Extraction: (n-1) times swap + heapify -> (n-1) * O(log n) = O(n log n).
//      T(n) = O(n) + O(n log n) = O(n log n)   in best, average AND worst case.
//
// COUNTING SORT:
//   Find max: O(n). Clear count: O(k). Count: O(n). Cumulative: O(k). Place: O(n). Copy: O(n).
//      T(n) = O(n + k)
//   If k = O(n) (values not much bigger than the number of elements) -> LINEAR time O(n).
//   If k is huge (e.g. sorting 10 numbers in the range 0..10^9) -> terrible: count array is enormous.
//
//
//ADVANCED SORTS - COMPARISON TABLE:
//
//   Parameter          | Shell                 | Heap                | Counting
//   -------------------+-----------------------+---------------------+---------------------------
//   Best case          | O(n log n)            | O(n log n)          | O(n + k)
//   Average case       | ~O(n^1.25)-O(n^1.5)   | O(n log n)          | O(n + k)
//   Worst case         | O(n^2) (n/2 gaps)     | O(n log n)          | O(n + k)
//   Extra space        | O(1)                  | O(1)                | O(n + k)
//   Stable?            | No                    | No                  | Yes (right-to-left pass)
//   In-place?          | Yes                   | Yes                 | No
//   Comparison-based?  | Yes                   | Yes                 | No
//   Best used when     | medium n, simple code | guaranteed n log n  | integers in a small range
//                      |                       | with O(1) memory    | (marks, ages, digits)
//
//
// EXAMINER TRICK QUESTIONS:
//   Q: What is the time complexity of BUILDING a heap?
//   A: O(n), not O(n log n). Half the nodes are leaves (0 work), a quarter move down 1 level, etc.
//      Sum = n/4*1 + n/8*2 + n/16*3 + ... <= n -> O(n).
//
//   Q: Why start building the heap from index n/2 - 1?
//   A: Indices n/2 to n-1 are leaves; a single leaf is already a valid heap, so there is nothing to fix.
//
//   Q: Heap Sort has guaranteed O(n log n) and O(1) space. Why is Quick Sort still faster in practice?
//   A: Heap Sort jumps between i and 2i+1 all over the array -> poor cache locality.
//      Quick Sort scans memory sequentially -> much better cache use.
//
//   Q: The lower bound for sorting is Omega(n log n). How can Counting Sort be O(n)?
//   A: That lower bound applies only to COMPARISON-based sorts. Counting Sort never compares
//      two elements; it uses the values as array indices.
//
//   Q: Why does the last loop of Counting Sort go from RIGHT to LEFT?
//   A: count[v] gives the LAST free position for v. Going right to left puts the last
//      occurrence of v in the last position, so equal elements keep their original order -> STABLE.
//      (This stability is what lets Radix Sort use Counting Sort digit by digit.)
//
//   Q: Can this Counting Sort handle negative numbers?
//   A: Not as written (arr[i] is used directly as an index). Fix: find min too, use
//      count[arr[i] - min], and make the count array of size (max - min + 1).
//
//   Q: Why is Shell Sort unstable when Insertion Sort is stable?
//   A: With gap > 1, an element jumps over the elements in between, so two equal elements
//      in different gap-chains can change their relative order.
//
//
// CONCEPTUAL CHECK - ANSWERS:
//
//   Q1: In a binary heap stored in an array, a node is at index i = 4.
//       At what index is its parent, and at what index is its left child?
//   A1: 0-based indexing (root at index 0, like our C code):
//         parent      = (i - 1) / 2 = 3 / 2 = 1   (integer division)
//         left child  = 2i + 1      = 9
//         right child = 2i + 2      = 10
//       1-based indexing (root at index 1, used in some textbooks):
//         parent      = i / 2       = 2
//         left child  = 2i          = 8
//         right child = 2i + 1      = 9
//       Exam tip: if the question does not say which, write "assuming 0-based indexing" first.
//
//   Q2: Why can Counting Sort achieve O(n) time while Merge Sort and Heap Sort
//       cannot be faster than O(n log n)?
//   A2: Merge Sort and Heap Sort are COMPARISON-based: they learn the order only by asking
//       "is a <= b?". Every comparison sort has a lower bound of Omega(n log n).
//       Counting Sort is NOT comparison-based: it never compares two elements, it uses the
//       values directly as array indices, so that lower bound does not apply to it.
//
//       Decision-tree proof of the lower bound:
//         - Any comparison sort can be drawn as a binary decision tree:
//           each internal node = one comparison, each leaf = one possible final order.
//         - n elements have n! possible orderings -> the tree needs at least n! leaves.
//         - A binary tree with n! leaves has height >= log2(n!).
//           Height = number of comparisons in the worst case.
//         - log2(n!) = Theta(n log n)   (Stirling's approximation)
//         -> every comparison sort needs Omega(n log n) comparisons in the worst case.
//         -> Merge Sort and Heap Sort are already OPTIMAL comparison sorts.
//
//       The catch for Counting Sort:
//         - Time is O(n + k), which is linear only when k = O(n) (small range of values).
//         - Needs O(n + k) extra space.
//         - Works only on integers (or keys that can be mapped to integers).
//         - e.g. 10 numbers in the range 0..10^9 -> far slower than Merge Sort.
