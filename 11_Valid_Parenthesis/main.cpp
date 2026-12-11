// LC 678 - Valid Parenthesis String (Striver Greedy L11)
// Goal: Determine if s (containing '(', ')', '*') can form a valid balanced parenthesis string.
// Progression: Recursion -> Memoization -> Tabulation -> Space-Optimized DP -> Greedy [minOpen, maxOpen]
#include <bits/stdc++.h>
using namespace std;


// 1. Recursion (Brute Force): Branch 3 ways whenever '*' is encountered
// TC: O(3^N) -> Worst case all '*' characters, branching into '(', ')', and ""
// SC: O(N)   -> Recursion call stack depth

bool solveRec(int idx, int openCount, const string& s) {
    if (openCount < 0) return false;
    if (idx == s.size()) return openCount == 0;

    if (s[idx] == '(') {
        return solveRec(idx + 1, openCount + 1, s);
    }
    if (s[idx] == ')') {
        return solveRec(idx + 1, openCount - 1, s);
    }

    // s[idx] == '*' -> try '(', ')', or empty ""
    return solveRec(idx + 1, openCount + 1, s) ||
           solveRec(idx + 1, openCount - 1, s) ||
           solveRec(idx + 1, openCount, s);
}

bool checkValidRec(const string& s) {
    return solveRec(0, 0, s);
}


// 2. Memoization (Top-Down DP): Cache (idx, openCount) states
// TC: O(N^2) -> N indices * at most N possible openCount values
// SC: O(N^2) -> 2D dp table + O(N) recursion call stack

bool solveMemo(int idx, int openCount, const string& s, vector<vector<int>>& dp) {
    if (openCount < 0) return false;
    if (idx == s.size()) return openCount == 0;
    if (dp[idx][openCount] != -1) return dp[idx][openCount];

    bool res = false;
    if (s[idx] == '(') {
        res = solveMemo(idx + 1, openCount + 1, s, dp);
    } else if (s[idx] == ')') {
        res = solveMemo(idx + 1, openCount - 1, s, dp);
    } else {
        res = solveMemo(idx + 1, openCount + 1, s, dp) ||
              solveMemo(idx + 1, openCount - 1, s, dp) ||
              solveMemo(idx + 1, openCount, s, dp);
    }

    return dp[idx][openCount] = res;
}

bool checkValidMemo(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n + 1, -1));
    return solveMemo(0, 0, s, dp);
}


// 3. Tabulation (Bottom-Up DP): Fill dp[idx][openCount] from idx = n - 1 down to 0
// TC: O(N^2) -> Nested loops over N indices and N openCount states
// SC: O(N^2) -> 2D dp table of size (N + 1) x (N + 1)

bool checkValidTab(const string& s) {
    int n = s.size();
    // dp[idx][openCount] = true if suffix s[idx..n-1] can balance starting with openCount
    vector<vector<bool>> dp(n + 1, vector<bool>(n + 1, false));

    // Base case: at idx == n, valid only if openCount == 0
    dp[n][0] = true;

    for (int idx = n - 1; idx >= 0; idx--) {
        for (int openCount = 0; openCount <= n; openCount++) {
            bool res = false;

            if (s[idx] == '(') {
                if (openCount + 1 <= n) res = dp[idx + 1][openCount + 1];
            } else if (s[idx] == ')') {
                if (openCount - 1 >= 0) res = dp[idx + 1][openCount - 1];
            } else {
                if (openCount + 1 <= n) res = res || dp[idx + 1][openCount + 1];
                if (openCount - 1 >= 0) res = res || dp[idx + 1][openCount - 1];
                res = res || dp[idx + 1][openCount];
            }

            dp[idx][openCount] = res;
        }
    }

    return dp[0][0];
}


// 4. Space-Optimized Tabulation: Keep only two 1D rows (curr and next)
// TC: O(N^2) -> Same transitions as tabulation
// SC: O(N)   -> Two 1D vectors of size (N + 1)

bool checkValidSpaceOpt(const string& s) {
    int n = s.size();
    vector<bool> next(n + 1, false), curr(n + 1, false);
    next[0] = true;

    for (int idx = n - 1; idx >= 0; idx--) {
        fill(curr.begin(), curr.end(), false);

        for (int openCount = 0; openCount <= n; openCount++) {
            bool res = false;

            if (s[idx] == '(') {
                if (openCount + 1 <= n) res = next[openCount + 1];
            } else if (s[idx] == ')') {
                if (openCount - 1 >= 0) res = next[openCount - 1];
            } else {
                if (openCount + 1 <= n) res = res || next[openCount + 1];
                if (openCount - 1 >= 0) res = res || next[openCount - 1];
                res = res || next[openCount];
            }

            curr[openCount] = res;
        }

        next = curr;
    }

    return next[0];
}


// 5. Optimal Greedy (Striver L11): Track [minOpen, maxOpen] reachable range
// TC: O(N) -> Single linear pass over s
// SC: O(1) -> Only two integer counters (minOpen, maxOpen)

bool checkValidGreedy(const string& s) {
    int minOpen = 0; // Minimum possible unmatched '('
    int maxOpen = 0; // Maximum possible unmatched '('

    for (char ch : s) {
        if (ch == '(') {
            minOpen++;
            maxOpen++;
        } else if (ch == ')') {
            minOpen--;
            maxOpen--;
        } else {
            // ch == '*' can act as ')' (-1), "" (0), or '(' (+1)
            minOpen--;
            maxOpen++;
        }

        // Even if every '*' so far acted as '(', there are still too many ')'
        if (maxOpen < 0) return false;

        // Clamp minOpen at 0 because negative openCount branches are invalid/pruned
        if (minOpen < 0) minOpen = 0;
    }

    // Valid if 0 unmatched '(' is within [minOpen, maxOpen] (since minOpen >= 0, check == 0)
    return minOpen == 0;
}

int main() {
    vector<pair<string, bool>> tests = {
        {"()", true},          // Example 1
        {"(*)", true},         // Example 2
        {"(*))", true},        // Example 3
        {"(", false},          // Example 4
        {"*)", true},          // Edge: leading '*' acts as '('
        {")*(", false},        // Edge: early ')' makes maxOpen < 0 immediately
        {"***", true},         // Edge: all '*' act as empty strings
        {"(((((*)))**", true}, // Edge: multiple '*' balancing deep nesting
        {"(((******))", true}, // Edge: extra '*' after closing act as empty ""
        {"(*()", true}         // Edge: '*' acts as empty "" between '(' and '('
    };

    cout << boolalpha;
    for (int t = 0; t < (int)tests.size(); t++) {
        const string& s = tests[t].first;
        bool expected = tests[t].second;

        cout << "Test " << t + 1 << " (\"" << s << "\") | Expected: " << expected
             << " | Rec: "      << checkValidRec(s)
             << " | Memo: "     << checkValidMemo(s)
             << " | Tab: "      << checkValidTab(s)
             << " | SpaceOpt: " << checkValidSpaceOpt(s)
             << " | Greedy: "   << checkValidGreedy(s) << "\n";
    }

    return 0;
}