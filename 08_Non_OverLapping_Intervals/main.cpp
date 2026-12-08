// LC 435 - Non-overlapping Intervals
// Goal: Minimum intervals to remove so the rest do not overlap (touching endpoints [1,2],[2,3] are valid).
// Key insight: Identical to "N Meetings in One Room" -> return n - maxNonOverlapping.
#include <bits/stdc++.h>
using namespace std;

bool compareByEnd(const vector<int>& a, const vector<int>& b) {
    return a[1] < b[1];
}

// -----------------------------------------------------------------------------
// 1. Brute Force: Sort by start time, then recursively Take or Skip each interval
// TC: O(2^N) -> Each interval branches into take/skip
// SC: O(N)   -> Recursion call stack depth
// -----------------------------------------------------------------------------
int solveBrute(int idx, int lastEnd, const vector<vector<int>>& intervals) {
    if (idx == (int)intervals.size()) return 0;

    int skip = solveBrute(idx + 1, lastEnd, intervals);

    int take = 0;
    if (intervals[idx][0] >= lastEnd) {
        take = 1 + solveBrute(idx + 1, intervals[idx][1], intervals);
    }

    return max(take, skip);
}

int eraseOverlapBrute(vector<vector<int>> intervals) {
    int n = intervals.size();
    sort(intervals.begin(), intervals.end(), compareByEnd); // Works identically!
    int maxKept = solveBrute(0, INT_MIN, intervals);
    return n - maxKept;
}

// -----------------------------------------------------------------------------
// 2. Optimal: Greedy (Sort by End Time Ascending)
// TC: O(N log N) -> Dominated by sorting (single pass takes O(N))
// SC: O(1)       -> Auxiliary space (O(log N) sort stack)
// -----------------------------------------------------------------------------
int eraseOverlapOptimal(vector<vector<int>> intervals) {
    int n = intervals.size();
    if (n == 0) return 0;

    sort(intervals.begin(), intervals.end(), compareByEnd);

    int kept = 1;
    int lastEnd = intervals[0][1];

    for (int i = 1; i < n; i++) {
        // Touching endpoints are non-overlapping in LC 435, so use >=
        if (intervals[i][0] >= lastEnd) {
            kept++;
            lastEnd = intervals[i][1];
        }
    }

    return n - kept;
}

int main() {
    vector<vector<int>> t1 = {{1, 2}, {2, 3}, {3, 4}, {1, 3}}; // Expected: 1 (remove [1,3])
    vector<vector<int>> t2 = {{1, 2}, {1, 2}, {1, 2}};         // Expected: 2 (keep one [1,2])
    vector<vector<int>> t3 = {{1, 100}, {2, 3}, {4, 5}};       // Expected: 1 (remove [1,100])

    cout << "Test 1 | Brute: " << eraseOverlapBrute(t1)
         << " | Optimal: " << eraseOverlapOptimal(t1) << "\n";

    cout << "Test 2 | Brute: " << eraseOverlapBrute(t2)
         << " | Optimal: " << eraseOverlapOptimal(t2) << "\n";

    cout << "Test 3 | Brute: " << eraseOverlapBrute(t3)
         << " | Optimal: " << eraseOverlapOptimal(t3) << "\n";

    return 0;
}