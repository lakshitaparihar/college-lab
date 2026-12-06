//LINEAR SEARCH (also called Sequential Search):
// Check every element one by one, from the first to the last, until the key is found
// or the array ends.
// Works on UNSORTED data, and on any structure you can walk through in order (arrays, linked lists).
// Time: Best O(1) (key at the first position), Average O(n), Worst O(n) (key at the end or not present)
// Space: O(1) (iterative version).

#include <stdio.h>

// 1. STANDARD (ITERATIVE) LINEAR SEARCH
// Returns the index of the FIRST occurrence of key, or -1 if key is not present.
// (-1 is used because it can never be a valid array index.)
int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key)
            return i;           // found: stop immediately
    }
    return -1;                  // loop finished without finding key
}

// 2. RECURSIVE LINEAR SEARCH
// Check index i; if it is not the key, search the rest of the array (i+1 onward).
// Call as: recursiveLinearSearch(arr, n, key, 0)
// Space: O(n) because of the recursion stack (one call per element in the worst case).
int recursiveLinearSearch(int arr[], int n, int key, int i) {
    if (i == n)                 // base case 1: reached the end -> not found
        return -1;
    if (arr[i] == key)          // base case 2: found
        return i;
    return recursiveLinearSearch(arr, n, key, i + 1);
}

// 3. SENTINEL LINEAR SEARCH (optimized version)
// The normal loop does TWO comparisons per element: "i < n" and "arr[i] == key".
// Trick: put the key itself at the last position (the "sentinel"). Now the loop is
// guaranteed to stop, so we can drop the "i < n" check -> about half the comparisons.
// Still O(n), only the constant factor improves. Needs an array we are allowed to modify.
int sentinelLinearSearch(int arr[], int n, int key) {
    int last = arr[n - 1];      // save the real last element
    arr[n - 1] = key;           // place the sentinel

    int i = 0;
    while (arr[i] != key)       // no "i < n" needed: the sentinel guarantees a stop
        i++;

    arr[n - 1] = last;          // restore the array

    if (i < n - 1 || arr[n - 1] == key)
        return i;               // found before the end, or the real last element is the key
    return -1;                  // only stopped because of the sentinel -> not found
}


int main() {
    int arr[] = {10, 50, 30, 70, 80, 20};
    int n = sizeof(arr) / sizeof(arr[0]);
    int keys[] = {30, 10, 20, 40};          // middle, first, last, not present
    int numKeys = sizeof(keys) / sizeof(keys[0]);

    printf("Array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n\n");

    for (int k = 0; k < numKeys; k++) {
        int key = keys[k];
        int r1 = linearSearch(arr, n, key);
        int r2 = recursiveLinearSearch(arr, n, key, 0);
        int r3 = sentinelLinearSearch(arr, n, key);

        printf("key = %d -> iterative: %d, recursive: %d, sentinel: %d", key, r1, r2, r3);
        if (r1 == -1)
            printf("   (not found)\n");
        else
            printf("   (found at index %d, position %d)\n", r1, r1 + 1);
    }
    return 0;
}


//LINEAR SEARCH - DRY RUN:
//
// arr = {10, 50, 30, 70, 80, 20}, n = 6
//
// key = 30:
//   i=0: 10 == 30? No
//   i=1: 50 == 30? No
//   i=2: 30 == 30? YES -> return 2           (3 comparisons)
//
// key = 40:
//   i=0..5: 10, 50, 30, 70, 80, 20 -> none equal 40
//   loop ends -> return -1                   (6 comparisons = n, the worst case)
//
//
//LINEAR SEARCH - TIME COMPLEXITY ANALYSIS:
//
// We count the number of key comparisons (arr[i] == key).
//
// BEST CASE: key is at index 0 -> 1 comparison -> O(1)
//
// WORST CASE: key is at the last index, or not present at all -> n comparisons -> O(n)
//
// AVERAGE CASE (successful search, key equally likely to be at any of the n positions):
//   If the key is at position 1 -> 1 comparison, position 2 -> 2 comparisons, ..., position n -> n.
//      Average = (1 + 2 + ... + n) / n = (n(n+1)/2) / n = (n+1)/2  -> O(n)
//   So on average you check about HALF the array, but half of n is still O(n).
//
// SPACE:
//   Iterative and sentinel -> O(1) (only i and key).
//   Recursive              -> O(n) (up to n calls on the stack).
//
// SENTINEL vs NORMAL (worst case, key not present):
//   Normal:   n+1 checks of "i < n"  +  n checks of "arr[i] == key"  = about 2n comparisons
//   Sentinel: about n+1 checks of "arr[i] != key" only               = about n comparisons
//   Both are O(n); the sentinel only halves the constant.
//
//
//LINEAR SEARCH vs BINARY SEARCH:
//
//   Parameter             | Linear Search            | Binary Search
//   ----------------------+--------------------------+---------------------------------
//   Data must be sorted?  | No                       | Yes
//   Best case             | O(1)                     | O(1)
//   Average / Worst case  | O(n)                     | O(log n)
//   Access needed         | Sequential (any order)   | Random access (jump to middle)
//   Works on linked list? | Yes, naturally           | Not efficiently (no O(1) middle)
//   Best used when        | small n, unsorted data,  | large sorted array,
//                         | searching only once      | many searches
//
//
// EXAMINER TRICK QUESTIONS:
//   Q: Why return -1 when the key is not found?
//   A: Valid indices are 0..n-1, so -1 can never be confused with a real position.
//
//   Q: If the array is sorted, is linear search still O(n)?
//   A: Yes, worst case is still O(n). But you can stop early: once arr[i] > key, the key
//      cannot appear later, so return -1. This helps unsuccessful searches but does not
//      change the Big-O. For sorted data, use Binary Search -> O(log n).
//
//   Q: When is linear search BETTER than binary search?
//   A: When the data is unsorted and you search only once (sorting first costs O(n log n),
//      more than one O(n) scan), when n is very small, or for linked lists.
//
//   Q: What does the code return if the key appears more than once?
//   A: The index of the FIRST occurrence, because it returns as soon as it finds a match.
//      To find ALL occurrences, do not return early: print/count every i where arr[i] == key.
//
//   Q: What is the purpose of the sentinel?
//   A: It guarantees the loop stops, which removes the "i < n" boundary check from every
//      iteration -> fewer comparisons (about n instead of 2n). The Big-O stays O(n).
