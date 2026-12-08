// LC 57 - Insert Interval
// Goal: Insert newInterval into a sorted, non-overlapping list of intervals and merge if necessary.
// Key insight: Because intervals is already sorted, partition into 3 zones (before, overlapping, after) in one pass.
#include <bits/stdc++.h>
using namespace std;

// -----------------------------------------------------------------------------
// 1. Brute Force: Append newInterval, sort everything, and run Merge Intervals (LC 56)
// TC: O(N log N) -> Dominated by sorting (N + 1) intervals (merge pass takes O(N))
// SC: O(N)       -> Copy of intervals + output vector ans
// -----------------------------------------------------------------------------
vector<vector<int>> insertBrute(vector<vector<int>> intervals, vector<int> newInterval) {
    intervals.push_back(newInterval);
    sort(intervals.begin(), intervals.end());

    vector<vector<int>> ans;
    ans.push_back(intervals[0]);

    for (int i = 1; i < (int)intervals.size(); i++) {
        // Overlap or touching endpoints: merge using max end time
        if (ans.back()[1] >= intervals[i][0]) {
            ans.back()[1] = max(ans.back()[1], intervals[i][1]);
        } else {
            ans.push_back(intervals[i]);
        }
    }

    return ans;
}

// -----------------------------------------------------------------------------
// 2. Optimal: Three-Phase Linear Scan (Before -> Merge Overlap -> After)
// TC: O(N) -> Single pass; index i visits each interval at most once
// SC: O(1) -> Auxiliary space (O(N) if counting the required output vector ans)
// -----------------------------------------------------------------------------
vector<vector<int>> insertOptimal(const vector<vector<int>>& intervals, vector<int> newInterval) {
    vector<vector<int>> ans;
    int n = intervals.size();
    int i = 0;

    // Phase 1: Add all intervals ending strictly before newInterval starts
    while (i < n && intervals[i][1] < newInterval[0]) {
        ans.push_back(intervals[i]);
        i++;
    }

    // Phase 2: Merge all intervals overlapping or touching newInterval
    while (i < n && intervals[i][0] <= newInterval[1]) {
        newInterval[0] = min(newInterval[0], intervals[i][0]);
        newInterval[1] = max(newInterval[1], intervals[i][1]);
        i++;
    }
    ans.push_back(newInterval);

    // Phase 3: Add all remaining intervals starting strictly after merged interval ends
    while (i < n) {
        ans.push_back(intervals[i]);
        i++;
    }

    return ans;
}

void printIntervals(const string& label, const vector<vector<int>>& res) {
    cout << label << ": [";
    for (int i = 0; i < (int)res.size(); i++) {
        cout << "[" << res[i][0] << "," << res[i][1] << "]";
        if (i + 1 < (int)res.size()) cout << ", ";
    }
    cout << "]\n";
}

int main() {
    // Sample 1: Single merge -> Expected: [[1,5], [6,9]]
    vector<vector<int>> iv1 = {{1, 3}, {6, 9}};
    vector<int> new1 = {2, 5};

    // Sample 2: Multi-interval merge -> Expected: [[1,2], [3,10], [12,16]]
    vector<vector<int>> iv2 = {{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}};
    vector<int> new2 = {4, 8};

    // Edge Case 1: Empty intervals -> Expected: [[5,7]]
    vector<vector<int>> iv3 = {};
    vector<int> new3 = {5, 7};

    // Edge Case 2: Insert at beginning (no overlap) -> Expected: [[1,2], [3,5], [6,9]]
    vector<vector<int>> iv4 = {{3, 5}, {6, 9}};
    vector<int> new4 = {1, 2};

    // Edge Case 3: Insert at end (no overlap) -> Expected: [[1,2], [3,5], [6,8]]
    vector<vector<int>> iv5 = {{1, 2}, {3, 5}};
    vector<int> new5 = {6, 8};

    // Edge Case 4: Swallows all existing intervals -> Expected: [[1,10]]
    vector<vector<int>> iv6 = {{2, 3}, {4, 5}, {7, 8}};
    vector<int> new6 = {1, 10};

    // Edge Case 5: Touching endpoints bridge two intervals -> Expected: [[1,6]]
    vector<vector<int>> iv7 = {{1, 2}, {5, 6}};
    vector<int> new7 = {2, 5};

    vector<pair<vector<vector<int>>, vector<int>>> tests = {
        {iv1, new1}, {iv2, new2}, {iv3, new3},
        {iv4, new4}, {iv5, new5}, {iv6, new6}, {iv7, new7}
    };

    for (int t = 0; t < (int)tests.size(); t++) {
        cout << "--- Test " << t + 1 << " ---\n";
        printIntervals("Brute  ", insertBrute(tests[t].first, tests[t].second));
        printIntervals("Optimal", insertOptimal(tests[t].first, tests[t].second));
    }

    return 0;
}