// Striver Greedy L6 - Job Sequencing Problem
// Goal: Maximize job count and total profit (each job takes 1 unit time and must finish <= deadline).
// Input format per job: {JobID, Deadline, Profit}
#include <bits/stdc++.h>
using namespace std;

// -----------------------------------------------------------------------------
// 1. Greedy + Linear Slot Scan (Standard Striver Approach)
// Idea: Sort by profit descending; place each job in the latest free slot <= deadline.
// TC: O(N log N + N * D) -> O(N^2) worst case when all deadlines are ~N (D = maxDeadline)
// SC: O(D)              -> Slot array of size maxDeadline + 1
// -----------------------------------------------------------------------------
vector<long long> jobSchedulingLinear(vector<vector<int>> jobs) {
    sort(jobs.begin(), jobs.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[2] > b[2];
    });

    int maxDeadline = 0;
    for (const auto& job : jobs) {
        maxDeadline = max(maxDeadline, job[1]);
    }

    vector<int> slot(maxDeadline + 1, -1); // -1 = free slot
    long long countJobs = 0;
    long long totalProfit = 0;

    for (const auto& job : jobs) {
        int id = job[0];
        int deadline = job[1];
        int profit = job[2];

        for (int t = deadline; t >= 1; t--) {
            if (slot[t] == -1) {
                slot[t] = id;
                countJobs++;
                totalProfit += profit;
                break;
            }
        }
    }

    return {countJobs, totalProfit};
}

// -----------------------------------------------------------------------------
// 2. Greedy + Min-Heap (Recommended for OAs with N <= 10^5)
// Idea: Sort by deadline ascending; heap size = used slots. Evict min profit if full.
// TC: O(N log N) -> Sorting + at most N pushes and N pops in priority_queue
// SC: O(N)       -> Min-heap stores at most min(N, maxDeadline) profits
// -----------------------------------------------------------------------------
vector<long long> jobSchedulingMinHeap(vector<vector<int>> jobs) {
    sort(jobs.begin(), jobs.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[1] < b[1];
    });

    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (const auto& job : jobs) {
        int deadline = job[1];
        int profit = job[2];

        if ((int)minHeap.size() < deadline) {
            minHeap.push(profit);
        } else if (!minHeap.empty() && profit > minHeap.top()) {
            minHeap.pop();
            minHeap.push(profit);
        }
    }

    long long countJobs = minHeap.size();
    long long totalProfit = 0;
    while (!minHeap.empty()) {
        totalProfit += minHeap.top();
        minHeap.pop();
    }

    return {countJobs, totalProfit};
}

// -----------------------------------------------------------------------------
// 3. Greedy + Disjoint Set Union (DSU)
// Idea: Sort by profit descending; parent[t] jumps directly to nearest free slot <= t.
// TC: O(N log N) -> Sorting + O(alpha(D)) amortized per DSU find/union
// SC: O(D)       -> Parent array of size maxDeadline + 1
// -----------------------------------------------------------------------------
int findFreeSlot(int t, vector<int>& parent) {
    if (parent[t] == t) return t;
    return parent[t] = findFreeSlot(parent[t], parent);
}

vector<long long> jobSchedulingDSU(vector<vector<int>> jobs) {
    sort(jobs.begin(), jobs.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[2] > b[2];
    });

    int maxDeadline = 0;
    for (const auto& job : jobs) {
        maxDeadline = max(maxDeadline, job[1]);
    }

    vector<int> parent(maxDeadline + 1);
    for (int t = 0; t <= maxDeadline; t++) {
        parent[t] = t;
    }

    long long countJobs = 0;
    long long totalProfit = 0;

    for (const auto& job : jobs) {
        int deadline = job[1];
        int profit = job[2];

        int freeSlot = findFreeSlot(deadline, parent);
        if (freeSlot > 0) {
            countJobs++;
            totalProfit += profit;
            parent[freeSlot] = findFreeSlot(freeSlot - 1, parent);
        }
    }

    return {countJobs, totalProfit};
}

int main() {
    vector<vector<int>> jobs1 = {{1, 4, 20}, {2, 1, 10}, {3, 1, 40}, {4, 1, 30}}; // Expected: 2 60
    vector<vector<int>> jobs2 = {{1, 2, 100}, {2, 1, 19}, {3, 2, 27}, {4, 1, 25}, {5, 1, 15}}; // Expected: 2 127

    auto r1_lin = jobSchedulingLinear(jobs1);
    auto r1_hp  = jobSchedulingMinHeap(jobs1);
    auto r1_dsu = jobSchedulingDSU(jobs1);

    cout << "Test 1 | Linear: " << r1_lin[0] << " " << r1_lin[1]
         << " | Heap: " << r1_hp[0] << " " << r1_hp[1]
         << " | DSU: " << r1_dsu[0] << " " << r1_dsu[1] << "\n";

    auto r2_lin = jobSchedulingLinear(jobs2);
    auto r2_hp  = jobSchedulingMinHeap(jobs2);
    auto r2_dsu = jobSchedulingDSU(jobs2);

    cout << "Test 2 | Linear: " << r2_lin[0] << " " << r2_lin[1]
         << " | Heap: " << r2_hp[0] << " " << r2_hp[1]
         << " | DSU: " << r2_dsu[0] << " " << r2_dsu[1] << "\n";

    return 0;
}