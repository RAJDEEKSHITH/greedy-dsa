// LC 55 - Jump Game | https://leetcode.com/problems/jump-game/
// Goal: Return true if you can reach index n - 1 starting from index 0.
// Key insight: Reachable indices form an unbroken prefix [0, maxReach] with no gaps.
#include <bits/stdc++.h>
using namespace std;

// 1. Brute Force: Try every jump length 1..nums[idx] recursively
// TC: O(2^N) -> Worst case every index branches to all remaining indices
// SC: O(N)   -> Recursion call stack depth
bool canJumpBrute(int idx, vector<int>& nums) {
    int n = nums.size();
    if (idx >= n - 1) return true;

    for (int step = 1; step <= nums[idx]; step++) {
        if (canJumpBrute(idx + step, nums)) return true;
    }
    return false;
}

// 2. Better (Top-Down DP / Memoization): Cache dead-end indices
// TC: O(N^2) -> N states, each loops up to N steps
// SC: O(N)   -> Memo array + recursion stack
bool canJumpMemo(int idx, vector<int>& nums, vector<int>& dp) {
    int n = nums.size();
    if (idx >= n - 1) return true;
    if (dp[idx] != -1) return dp[idx];

    for (int step = 1; step <= nums[idx]; step++) {
        if (canJumpMemo(idx + step, nums, dp)) {
            return dp[idx] = 1;
        }
    }
    return dp[idx] = 0;
}

// 3. Optimal: Greedy (Track Farthest Reachable Index)
// TC: O(N) -> Single pass through nums
// SC: O(1) -> Only one integer variable
bool canJumpOptimal(vector<int>& nums) {
    int n = nums.size();
    int maxReach = 0;
    for (int i = 0; i < n; i++) {
        if (i > maxReach) return false;
        maxReach = max(maxReach, i + nums[i]);
        if (maxReach >= n - 1) return true;
    }
    return true;
}

int main() {
    vector<int> nums1 = {2, 3, 1, 1, 4}; // Expected: 1
    vector<int> nums2 = {3, 2, 1, 0, 4}; // Expected: 0

    // 1. Calling Brute Force
    cout << "Brute 1  : " << canJumpBrute(0, nums1) << "\n";
    cout << "Brute 2  : " << canJumpBrute(0, nums2) << "\n";

    // 2. Calling Memoization (create a fresh dp array per test case)
    vector<int> dp1(nums1.size(), -1);
    vector<int> dp2(nums2.size(), -1);
    cout << "Memo 1   : " << canJumpMemo(0, nums1, dp1) << "\n";
    cout << "Memo 2   : " << canJumpMemo(0, nums2, dp2) << "\n";

    // 3. Calling Optimal
    cout << "Opt 1    : " << canJumpOptimal(nums1) << "\n";
    cout << "Opt 2    : " << canJumpOptimal(nums2) << "\n";

    return 0;
}