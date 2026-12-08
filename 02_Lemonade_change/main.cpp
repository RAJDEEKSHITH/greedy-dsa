// LC 860 - Lemonade Change | https://leetcode.com/problems/lemonade-change/
// Goal: Return true if every customer ($5, $10, or $20) gets exact change starting from $0.
// Key insight: $5 bills are more versatile than $10 bills, so always spend $10 + $5 before three $5s.
#include <bits/stdc++.h>
using namespace std;

// 1. Brute Force: Recursion / Backtracking
// Explores BOTH change combinations whenever a $20 arrives and both options are valid.
// TC: O(2^N) -> Worst case when $20 bills repeatedly branch into two valid choices
// SC: O(N)   -> Recursion call stack depth
bool solveBrute(int idx, int five, int ten, vector<int>& bills) {
    if (idx == bills.size()) return true;

    if (bills[idx] == 5) {
        return solveBrute(idx + 1, five + 1, ten, bills);
    } 
    else if (bills[idx] == 10) {
        if (five == 0) return false;
        return solveBrute(idx + 1, five - 1, ten + 1, bills);
    } 
    else { // bills[idx] == 20
        bool option1 = false, option2 = false;
        if (ten >= 1 && five >= 1) {
            option1 = solveBrute(idx + 1, five - 1, ten - 1, bills);
        }
        if (five >= 3) {
            option2 = solveBrute(idx + 1, five - 3, ten, bills);
        }
        return option1 || option2;
    }
}

bool lemonadeChangeBrute(vector<int>& bills) {
    return solveBrute(0, 0, 0, bills);
}

// 2. Optimal: Greedy
// Always prioritize giving ($10 + $5) over ($5 + $5 + $5) for a $20 bill.
// TC: O(N) -> Single pass through bills
// SC: O(1) -> Only two integer counters
bool lemonadeChangeOptimal(vector<int>& bills) {
    int five = 0, ten = 0;

    for (int bill : bills) {
        if (bill == 5) {
            five++;
        } 
        else if (bill == 10) {
            if (five == 0) return false;
            five--;
            ten++;
        } 
        else { // bill == 20
            if (ten >= 1 && five >= 1) {
                ten--;
                five--;
            } else if (five >= 3) {
                five -= 3;
            } else {
                return false;
            }
        }
    }

    return true;
}

int main() {
    vector<int> b1 = {5, 5, 5, 10, 20};   // Expected: 1 (true)
    vector<int> b2 = {5, 5, 10, 10, 20};  // Expected: 0 (false)
    vector<int> b3 = {5, 10, 10};         // Expected: 0 (false - traps scalar sum logic)

    cout << lemonadeChangeOptimal(b1) << "\n";
    cout << lemonadeChangeOptimal(b2) << "\n";
    cout << lemonadeChangeOptimal(b3) << "\n";
    return 0;
}