// GFG - Shortest Job First (Average Waiting Time)
// Goal: Minimize average waiting time across all processes (all arrive at t = 0).
// Key insight: Running shorter jobs first minimizes the delay added to every remaining job.
#include <bits/stdc++.h>
using namespace std;

// 1. Brute Force: Try all N! execution orders (permutations)
// TC: O(N! * N) -> N! permutations, O(N) to compute waiting time for each
// SC: O(N)      -> Copy of burst times (or recursion stack)
long long sjfBrute(vector<int> bt) {
    int n = bt.size();
    sort(bt.begin(), bt.end()); // Required so next_permutation visits all permutations

    long long minTotalWait = LLONG_MAX;

    do {
        long long currTime = 0, totalWait = 0;
        for (int burst : bt) {
            totalWait += currTime;
            currTime += burst;
        }
        minTotalWait = min(minTotalWait, totalWait);
    } while (next_permutation(bt.begin(), bt.end()));

    return minTotalWait / n;
}

// 2. Optimal: Greedy (Shortest Job First)
// TC: O(N log N) -> Dominated by sorting (single pass takes O(N))
// SC: O(1) auxiliary
long long sjfOptimal(vector<int>& bt) {
    int n = bt.size();
    sort(bt.begin(), bt.end());

    long long currTime = 0;
    long long totalWait = 0;

    for (int burst : bt) {
        totalWait += currTime;
        currTime += burst;
    }

    return totalWait / n;
}

int main() {
    vector<int> bt1 = {4, 3, 7, 1, 2}; // Sorted: {1, 2, 3, 4, 7} -> Waits: 0+1+3+6+10 = 20 -> 20/5 = 4
    vector<int> bt2 = {1, 2, 3, 4};    // Waits: 0+1+3+6 = 10 -> 10/4 = 2

    cout << "Brute:   " << sjfBrute(bt1) << "\n";
    cout << "Optimal: " << sjfOptimal(bt1) << "\n";
    cout << "Optimal: " << sjfOptimal(bt2) << "\n";
    return 0;
}