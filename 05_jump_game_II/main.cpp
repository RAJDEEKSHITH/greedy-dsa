// LC 45 - Jump Game II (OA-Safe with Unreachable Guard)
// Goal: Minimum jumps to reach index n - 1 from index 0; return -1 if unreachable.
#include <bits/stdc++.h>
using namespace std;

// 1. Brute Force: Recursive DFS
// TC: O(2^N) | SC: O(N) stack
int jumpBrute(int idx, vector<int>& nums) {
    int n = nums.size();
    if (idx >= n - 1) return 0;

    int minJumps = 1e9;
    for (int step = 1; step <= nums[idx]; step++) {
        int subRes = jumpBrute(idx + step, nums);
        if (subRes != -1) {
            minJumps = min(minJumps, 1 + subRes);
        }
    }

    return (minJumps == 1e9) ? -1 : minJumps;
}

// 2. Optimal: Greedy Window Expansion (Implicit BFS)
// TC: O(N) | SC: O(1)
int jumpOptimal(vector<int>& nums) {
    int n = nums.size();
    int jumps = 0;
    int start = 0, end = 0;

    while (end < n - 1) {
        int farthest = 0;
        for (int i = start; i <= end; i++) {
            farthest = max(farthest, i + nums[i]);
        }

        start = end + 1;
        end = farthest;

        // If the new window is empty (start > end), no progress was made -> stuck
        if (start > end) return -1;

        jumps++;
    }

    return jumps;
}

int main() {
    vector<int> nums1 = {2, 3, 1, 1, 4}; // Expected: 2
    vector<int> nums2 = {3, 2, 1, 0, 4}; // Expected: -1 (stuck at index 3)

    cout << "Test 1 | Brute: " << jumpBrute(0, nums1)
         << " | Optimal: " << jumpOptimal(nums1) << "\n";

    cout << "Test 2 | Brute: " << jumpBrute(0, nums2)
         << " | Optimal: " << jumpOptimal(nums2) << "\n";

    return 0;
}