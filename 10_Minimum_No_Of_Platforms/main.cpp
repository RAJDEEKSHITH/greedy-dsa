// Striver Greedy - Minimum Number of Platforms Required for a Railway
// Goal: Find the minimum platforms needed so no train waits (simultaneous arrival & departure need 2 platforms).
// Key insight: Peak simultaneous trains at the station == minimum platforms required.
#include <bits/stdc++.h>
using namespace std;

// -----------------------------------------------------------------------------
// 1. Brute Force: Freeze time at each train's arrival and count active trains
// TC: O(N^2) -> Nested loop comparing every pair of trains (i, j)
// SC: O(1)   -> No extra data structures used
// -----------------------------------------------------------------------------
int findPlatformBrute(const vector<int>& Arrival, const vector<int>& Departure) {
    int n = Arrival.size();
    int maxPlatforms = 0;

    for (int i = 0; i < n; i++) {
        int platformsNeeded = 1; // Train i itself

        for (int j = 0; j < n; j++) {
            if (i == j) continue;

            // Train j occupies a platform at t = Arrival[i] if it arrived at or before
            // Arrival[i] and departs at or after Arrival[i] (inclusive because platforms cannot be shared)
            if (Arrival[j] <= Arrival[i] && Arrival[i] <= Departure[j]) {
                platformsNeeded++;
            }
        }

        maxPlatforms = max(maxPlatforms, platformsNeeded);
    }

    return maxPlatforms;
}

// -----------------------------------------------------------------------------
// 2. Better / Intuitive Optimal: Sort by Arrival Time + Min-Heap of Departures
// TC: O(N log N) -> O(N log N) sorting + N pushes and at most N pops (each O(log N))
// SC: O(N)       -> Vector of (arrival, departure) pairs + min-heap of active departures
// -----------------------------------------------------------------------------
int findPlatformMinHeap(const vector<int>& Arrival, const vector<int>& Departure) {
    int n = Arrival.size();
    if (n == 0) return 0;

    vector<pair<int, int>> trains(n);
    for (int i = 0; i < n; i++) {
        trains[i] = {Arrival[i], Departure[i]};
    }
    sort(trains.begin(), trains.end());

    // Min-heap tracks the earliest departure time among currently occupied platforms
    priority_queue<int, vector<int>, greater<int>> pq;
    int maxPlatforms = 0;

    for (int i = 0; i < n; i++) {
        int currArr = trains[i].first;
        int currDep = trains[i].second;

        // Free platforms whose trains departed strictly before currArr
        // ('<' instead of '<=' because arrival == departure cannot share a platform)
        while (!pq.empty() && pq.top() < currArr) {
            pq.pop();
        }

        pq.push(currDep);
        maxPlatforms = max(maxPlatforms, (int)pq.size());
    }

    return maxPlatforms;
}

// -----------------------------------------------------------------------------
// 3. Space-Optimal: Sort Arrivals & Departures Separately + Two-Pointer Sweep
// TC: O(N log N) -> Sorting Arrival and Departure arrays + O(2N) two-pointer pass
// SC: O(1)       -> Auxiliary space if sorting in-place (O(log N) sort stack)
// -----------------------------------------------------------------------------
int findPlatformOptimal(vector<int> Arrival, vector<int> Departure) {
    int n = Arrival.size();
    if (n == 0) return 0;

    sort(Arrival.begin(), Arrival.end());
    sort(Departure.begin(), Departure.end());

    int i = 0, j = 0;
    int count = 0, maxCount = 0;

    while (i < n) {
        // Process arrival before departure on ties ('<=') since platforms cannot be shared
        if (Arrival[i] <= Departure[j]) {
            count++;
            i++;
        } else {
            count--;
            j++;
        }
        maxCount = max(maxCount, count);
    }

    return maxCount;
}

int main() {
    vector<pair<vector<int>, vector<int>>> tests = {
        // Test 1: Sample 1 -> Expected: 3
        {{900, 940, 950, 1100, 1500, 1800}, {910, 1200, 1120, 1130, 1900, 2000}},

        // Test 2: Sample 2 -> Expected: 1
        {{900, 1100, 1235}, {1000, 1200, 1240}},

        // Test 3 (Edge): Exact timestamp collision (arrival == departure) -> Expected: 2
        {{900, 1000}, {1000, 1100}},

        // Test 4 (Edge): Multiple trains arriving at the exact same minute -> Expected: 3
        {{900, 900, 900}, {930, 940, 950}},

        // Test 5 (Edge): All trains arrive before any departs -> Expected: 4
        {{900, 910, 920, 930}, {1000, 1010, 1020, 1030}},

        // Test 6 (Edge): Single train -> Expected: 1
        {{1200}, {1300}}
    };

    for (int t = 0; t < (int)tests.size(); t++) {
        const auto& arr = tests[t].first;
        const auto& dep = tests[t].second;

        cout << "Test " << t + 1
             << " | Brute: "   << findPlatformBrute(arr, dep)
             << " | MinHeap: " << findPlatformMinHeap(arr, dep)
             << " | Optimal: " << findPlatformOptimal(arr, dep) << "\n";
    }

    return 0;
}