#include <bits/stdc++.h>
using namespace std;


// LC 455 - Assign Cookies | https://leetcode.com/problems/assign-cookies/
// Goal: Max children satisfied where each child gets at most 1 cookie (s[j] >= g[i]).
// Edge case: Fewer cookies than children, or all cookies smaller than min greed.

// Brute Force: Linear scan for smallest valid cookie per child
// TC: O(N * M)
// SC: O(M)
int findContentChildrenBrute(vector<int>& g, vector<int>& s) {
    int n = g.size(), m = s.size();
    vector<bool> used(m, false);
    int ans = 0;

    for (int i = 0; i < n; i++) {
        int best = -1;
        for (int j = 0; j < m; j++) {
            if (!used[j] && s[j] >= g[i]) {
                if (best == -1 || s[j] < s[best]) {
                    best = j;
                }
            }
        }
        if (best != -1) {
            used[best] = true;
            ans++;
        }
    }
    return ans;
}

// Optimal: Sort + Two Pointers
// TC: O(N log N + M log M)
// SC: O(1) auxiliary
int findContentChildrenOptimal(vector<int>& g, vector<int>& s) {
    int n = g.size(), m = s.size();
    sort(g.begin(), g.end());
    sort(s.begin(), s.end());

    int child = 0, cookie = 0;

    while (child < n && cookie < m) {
        if (s[cookie] >= g[child]) {
            child++;
        }
        cookie++;
    }

    return child;
}

int main() {
    vector<int> g = {1, 2, 3};
    vector<int> s = {1, 1};

    cout << "Brute:   " << findContentChildrenBrute(g, s) << "\n";
    cout << "Optimal: " << findContentChildrenOptimal(g, s) << "\n";
    vector<int> g1 = {1, 2, 3}, s1 = {1, 1};       // Expected: 1
    vector<int> g2 = {1, 2}, s2 = {1, 2, 3};       // Expected: 2
    vector<int> g3 = {5, 6}, s3 = {1, 2};          // Expected: 0 (edge case)

    cout << findContentChildrenOptimal(g1, s1) << "\n";
    cout << findContentChildrenOptimal(g2, s2) << "\n";
    cout << findContentChildrenOptimal(g3, s3) << "\n";
    return 0;
}