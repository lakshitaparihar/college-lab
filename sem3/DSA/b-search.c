//BINARY SEARCH:
// Works ONLY on a SORTED array.
// Look at the MIDDLE element:
//   - if it equals the key -> found
//   - if the key is smaller -> it can only be in the LEFT half, throw away the right half
//   - if the key is bigger  -> it can only be in the RIGHT half, throw away the left half
// Every step throws away half of the remaining elements -> very fast.
// Time: Best O(1) (key is the first middle), Average O(log n), Worst O(log n)
// Space: O(1) iterative, O(log n) recursive (stack).
// Needs RANDOM ACCESS (jump straight to arr[mid]) -> great for arrays, bad for linked lists.

#include <stdio.h>

// 1. STANDARD (ITERATIVE) BINARY SEARCH
// Returns the index of key, or -1 if key is not present.
int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;              // search space is arr[low..high]

    while (low <= high) {                   // "<=" : a search space of ONE element must still be checked
        int mid = low + (high - low) / 2;   // same as (low+high)/2 but avoids int overflow

        if (arr[mid] == key)
            return mid;                     // found
        else if (arr[mid] < key)
            low = mid + 1;                  // key is bigger -> search right half
        else
            high = mid - 1;                 // key is smaller -> search left half
    }
    return -1;                              // low > high -> search space is empty -> not found
}

// 2. RECURSIVE BINARY SEARCH
// Call as: recursiveBinarySearch(arr, 0, n - 1, key)
// Recurrence: T(n) = T(n/2) + O(1)  -> O(log n). Stack depth log n -> O(log n) space.
int recursiveBinarySearch(int arr[], int low, int high, int key) {
    if (low > high)                         // base case: empty search space -> not found
        return -1;

    int mid = low + (high - low) / 2;

    if (arr[mid] == key)
        return mid;
    else if (arr[mid] < key)
        return recursiveBinarySearch(arr, mid + 1, high, key);   // right half
    else
        return recursiveBinarySearch(arr, low, mid - 1, key);    // left half
}

// 3. FIRST OCCURRENCE (when the array has DUPLICATES)
// Standard binary search returns ANY matching index. To get the FIRST one:
// when we find the key, remember it, but keep searching LEFT for an earlier copy.
// (For the LAST occurrence: on a match, set ans = mid and go RIGHT with low = mid + 1.)
int firstOccurrence(int arr[], int n, int key) {
    int low = 0, high = n - 1, ans = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == key) {
            ans = mid;                      // possible answer...
            high = mid - 1;                 // ...but an earlier copy may exist on the left
        }
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return ans;
}


int main() {
    int arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};   // MUST be sorted
    int n = sizeof(arr) / sizeof(arr[0]);
    int keys[] = {23, 2, 91, 50};                         // middle-ish, first, last, not present
    int numKeys = sizeof(keys) / sizeof(keys[0]);

    printf("Array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n\n");

    for (int k = 0; k < numKeys; k++) {
        int key = keys[k];
        int r1 = binarySearch(arr, n, key);
        int r2 = recursiveBinarySearch(arr, 0, n - 1, key);

        printf("key = %d -> iterative: %d, recursive: %d", key, r1, r2);
        if (r1 == -1)
            printf("   (not found)\n");
        else
            printf("   (found at index %d)\n", r1);
    }

    // duplicates: standard search may return any copy, firstOccurrence returns the first
    int dup[] = {1, 4, 4, 4, 4, 4, 7, 9};
    int m = sizeof(dup) / sizeof(dup[0]);

    printf("\nArray with duplicates: ");
    for (int i = 0; i < m; i++)
        printf("%d ", dup[i]);
    printf("\n");
    printf("key = 4 -> standard: %d, first occurrence: %d\n",
           binarySearch(dup, m, 4), firstOccurrence(dup, m, 4));

    return 0;
}


//BINARY SEARCH - DRY RUN:
//
// arr   = { 2,  5,  8, 12, 16, 23, 38, 56, 72, 91}
// index =   0   1   2   3   4   5   6   7   8   9
//
// key = 23 (found):
//   low=0, high=9 -> mid=4: arr[4]=16 < 23 -> go right, low = 5
//   low=5, high=9 -> mid=7: arr[7]=56 > 23 -> go left,  high = 6
//   low=5, high=6 -> mid=5: arr[5]=23 == 23 -> return 5        (3 steps)
//
// key = 50 (not found):
//   low=0, high=9 -> mid=4: 16 < 50 -> low = 5
//   low=5, high=9 -> mid=7: 56 > 50 -> high = 6
//   low=5, high=6 -> mid=5: 23 < 50 -> low = 6
//   low=6, high=6 -> mid=6: 38 < 50 -> low = 7
//   low=7 > high=6 -> loop ends -> return -1                    (4 steps)
//   Linear search would have needed 10 comparisons here.
//
// key = 4 in {1, 4, 4, 4, 4, 4, 7, 9} (duplicates):
//   standard: low=0, high=7 -> mid=3: arr[3]=4 -> return 3     (a 4, but NOT the first one)
//   first occurrence:
//     mid=3: 4 == 4 -> ans=3, high=2
//     mid=1: 4 == 4 -> ans=1, high=0
//     mid=0: 1 < 4  -> low=1
//     low=1 > high=0 -> return ans = 1                          (the first 4)
//
//
//BINARY SEARCH - TIME COMPLEXITY ANALYSIS:
//
// Each step does O(1) work (one comparison) and halves the search space:
//      n -> n/2 -> n/4 -> ... -> 1
// After k steps the size is n / 2^k. The search ends when n / 2^k = 1:
//      2^k = n  ->  k = log2(n)
//   so at most floor(log2 n) + 1 steps -> O(log n).
//
// As a recurrence (recursive version):
//      T(n) = T(n/2) + O(1)
//             |         |
//             |         +-- compare with the middle
//             +-- ONE recursive call on half the array (not two, like merge sort)
//   Master Theorem: a = 1, b = 2, k = 0
//      log_2(1) = 0 = k  -> Case 2 -> T(n) = O(n^0 * log n) = O(log n)
//
// BEST CASE:    key is at the first mid -> 1 comparison -> O(1)
// WORST CASE:   key is not present, or found at the last step -> floor(log2 n) + 1 -> O(log n)
// AVERAGE CASE: O(log n)
//
// SPACE: iterative O(1) (only low, high, mid). Recursive O(log n) (stack depth = number of halvings).
//
// How fast is log n?
//      n = 1,000          -> about 10 steps   (linear search: up to 1,000)
//      n = 1,000,000      -> about 20 steps   (linear search: up to 1,000,000)
//      n = 1,000,000,000  -> about 30 steps
//
//
//BINARY SEARCH vs LINEAR SEARCH:
//
//   Parameter             | Linear Search            | Binary Search
//   ----------------------+--------------------------+---------------------------------
//   Data must be sorted?  | No                       | Yes
//   Best case             | O(1)                     | O(1)
//   Average / Worst case  | O(n)                     | O(log n)
//   Space (iterative)     | O(1)                     | O(1)
//   Access needed         | Sequential               | Random access (jump to middle)
//   Works on linked list? | Yes                      | Not efficiently (finding mid is O(n))
//   Strategy              | Brute force              | Divide and Conquer (decrease and conquer)
//   Best used when        | small / unsorted data,   | large sorted array,
//                         | searching only once      | many searches
//
//
// EXAMINER TRICK QUESTIONS:
//   Q: Why mid = low + (high - low) / 2 instead of (low + high) / 2?
//   A: If low and high are both large (close to INT_MAX), low + high overflows int and
//      becomes negative. low + (high - low) / 2 gives the same value without overflow.
//
//   Q: Why "while (low <= high)" and not "while (low < high)"?
//   A: When low == high there is still ONE element left to check. With "<", that element
//      is skipped, so a key at that position would be reported as not found.
//
//   Q: Why low = mid + 1 and high = mid - 1, not low = mid / high = mid?
//   A: arr[mid] has already been checked, so it is excluded. With low = mid, when
//      high = low + 1, mid stays equal to low forever -> INFINITE LOOP.
//
//   Q: Can binary search be used on an unsorted array?
//   A: No. Throwing away half is only correct because sorting guarantees everything left of
//      mid is smaller and everything right is bigger. Sort first (O(n log n)) -> worth it
//      only if you will search many times.
//
//   Q: Can binary search be used on a linked list?
//   A: Not efficiently. Reaching the middle node takes O(n) steps, so the total becomes O(n),
//      no better than linear search.
//
//   Q: Which index is returned if the key appears more than once?
//   A: Any one of them (whichever mid hits first). Use the first/last occurrence version
//      to get a specific one. Count of key = last - first + 1.
//
//   Q: Is ternary search (split into 3 parts) faster than binary search?
//   A: No. It takes log3(n) steps but needs 2 comparisons per step -> 2*log3(n) is about
//      1.26*log2(n) comparisons, MORE than binary search.
