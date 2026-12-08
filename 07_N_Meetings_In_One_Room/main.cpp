// Striver Greedy - N Meetings in One Room
// Goal: Max non-overlapping meetings in 1 room (start[i] == prevEnd counts as overlapping).
// Key insight: Sort by end time ascending; greedily pick the meeting that finishes earliest.
#include <bits/stdc++.h>
using namespace std;

struct Meeting {
    int start;
    int end;
};

// Comparator: Sort by end time ascending (tie-break by start time ascending)
bool compareByEnd(const Meeting& a, const Meeting& b) {
    if (a.end != b.end) return a.end < b.end;
    return a.start < b.start;
}

// -----------------------------------------------------------------------------
// 1. Brute Force: Sorted by end time, recursively Take or Skip
// TC: O(2^N) | SC: O(N)
// -----------------------------------------------------------------------------
int solveBrute(int idx, int lastEnd, const vector<Meeting>& meetings) {
    if (idx == (int)meetings.size()) return 0;

    int skip = solveBrute(idx + 1, lastEnd, meetings);

    int take = 0;
    if (meetings[idx].start > lastEnd) {
        take = 1 + solveBrute(idx + 1, meetings[idx].end, meetings);
    }

    return max(take, skip);
}

int maxMeetingsBrute(vector<int>& start, vector<int>& end) {
    int n = start.size();
    vector<Meeting> meetings(n);
    for (int i = 0; i < n; i++) meetings[i] = {start[i], end[i]};

    sort(meetings.begin(), meetings.end(), compareByEnd); // Uses same comparator
    return solveBrute(0, -1, meetings);
}

// -----------------------------------------------------------------------------
// 2. Optimal: Greedy (Sort by End Time Ascending)
// TC: O(N log N) -> Dominated by sorting (single linear scan takes O(N))
// SC: O(N)       -> Vector of Meeting structs (O(1) auxiliary beyond input pairing)
// -----------------------------------------------------------------------------
int maxMeetingsOptimal(vector<int>& start, vector<int>& end) {
    int n = start.size();
    if (n == 0) return 0;

    vector<Meeting> meetings(n);
    for (int i = 0; i < n; i++) {
        meetings[i] = {start[i], end[i]};
    }

    sort(meetings.begin(), meetings.end(), compareByEnd);

    int count = 1;
    int lastEnd = meetings[0].end;

    for (int i = 1; i < n; i++) {
        if (meetings[i].start > lastEnd) {
            count++;
            lastEnd = meetings[i].end;
        }
    }

    return count;
}

int main() {
    vector<int> s1 = {1, 3, 0, 5, 8, 5};
    vector<int> e1 = {2, 4, 6, 7, 9, 9}; // Expected: 4 -> (1,2), (3,4), (5,7), (8,9)

    vector<int> s2 = {10, 12, 20};
    vector<int> e2 = {20, 25, 30};      // Expected: 1 -> (20,30) overlaps with (10,20)

    cout << "Test 1 | Brute: " << maxMeetingsBrute(s1, e1)
         << " | Optimal: " << maxMeetingsOptimal(s1, e1) << "\n";

    cout << "Test 2 | Brute: " << maxMeetingsBrute(s2, e2)
         << " | Optimal: " << maxMeetingsOptimal(s2, e2) << "\n";

    return 0;
}