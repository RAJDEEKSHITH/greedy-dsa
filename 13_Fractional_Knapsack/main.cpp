#include <bits/stdc++.h>

using namespace std;

/**
 * Time Complexity: O(N log N)
 *   - Pairing values and weights takes O(N).
 *   - Sorting N items based on their value-to-weight ratio takes O(N log N).
 *   - Iterating through the sorted items takes O(N).
 *
 * Space Complexity: O(N)
 *   - Storing N items in an auxiliary vector of pairs takes O(N) space.
 *   - (Note: Can be reduced to O(1) auxiliary space if we sort an index array or 
 *      modify input structures directly, though std::sort still uses O(log N) stack space).
 */
double fractionalKnapsack(vector<long long>& val, vector<long long>& wt, long long capacity) {
    int n = val.size();
    
    // Store items as {value, weight} pairs
    vector<pair<long long, long long>> items(n);
    for (int i = 0; i < n; ++i) {
        items[i] = {val[i], wt[i]};
    }

    // Sort items in descending order of value/weight ratio.
    // Using cross-multiplication (a.val * b.wt > b.val * a.wt) avoids floating-point precision issues.
    // __int128 prevents overflow since val and wt are up to long long.
    sort(items.begin(), items.end(), [](const pair<long long, long long>& a, const pair<long long, long long>& b) {
        return (__int128)a.first * b.second > (__int128)b.first * a.second;
    });

    double maxValue = 0.0;

    for (int i = 0; i < n; ++i) {
        if (capacity == 0) break;

        long long itemVal = items[i].first;
        long long itemWt = items[i].second;

        if (itemWt <= capacity) {
            // Take the entire item
            maxValue += itemVal;
            capacity -= itemWt;
        } else {
            // Take the remaining fraction of the item that fits
            maxValue += itemVal * ((double)capacity / itemWt);
            capacity = 0;
        }
    }

    return maxValue;
}

int main() {
    vector<long long> val = {60, 100, 120};
    vector<long long> wt = {10, 20, 30};
    long long capacity = 50;

    cout << fixed << setprecision(6) << fractionalKnapsack(val, wt, capacity) << "\n";
    // Output: 240.000000

    return 0;
}