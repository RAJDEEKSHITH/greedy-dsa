# 🎯 Range-Based Greedy & Interval Optimization — Infosys SP/DSE OA Notes

> **📌 Infosys Specialist Programmer (SP) & Digital Specialist Engineer (DSE)**
>
> Recent offline coding assessments (including the November 2026 drives) typically feature a **3-hour, 3-question test structure** with an Easy/Medium problem focused heavily on **Greedy + Sorting or Interval/Range Optimization**, alongside DP and Graph/BFS problems.

---

## 🧠 Understanding the 3 Range-Based Greedy Families

"Range-based greedy" splits into distinct algorithmic families.

Both of the following show up frequently in Infosys OAs:

### 1️⃣ Reachable State / Value Range — `[minVal, maxVal]`

- Compressing an `O(N²)` DP state into a contiguous `[low, high]` bound.
- Example: **LC 678 — Valid Parenthesis String**.

### 2️⃣ Coordinate / Interval Range — `[start, end]`

- Merging, covering, or scheduling segments on a 1D line.
- Examples: **Minimum Platforms, Jump Game, Activity Selection**.

---

# 1️⃣ Pattern 1: Reachable State Range — `[minState, maxState]`

## 🔍 When to Spot It

At each step `i`, an integer state can shift within a bounded step range `[-Δ1, +Δ2]` (e.g., `{-1, 0, +1}`), and you must:

- Check if a target state is valid at the end.
- Or keep the state within valid bounds `[L, R]`.

## 📚 Example Problems

- **LC 678** — Valid Parenthesis String
- **LC 2116** — Check if a Parentheses String Can Be Valid
- **LC 45** — Jump Game II (tracking the current reachable index window `[currStart, currEnd]`)
- **State-Bounded Path / Energy Problems**
  - Given step choices `{-1, 0, +1}`, check if a robot stays inside safe altitude bounds `[L_i, R_i]` at every step `i`.

## 💻 Generalized C++ Template

**Complexity:**
- Time: `O(N)`
- Space: `O(1)`

```cpp
bool canReachTargetRange(const vector<int>& arr, int initialState, int targetLow, int targetHigh) {
    long long minState = initialState;
    long long maxState = initialState;

    for (int i = 0; i < (int)arr.size(); ++i) {
        // 1. Expand [minState, maxState] using worst-case and best-case transitions at step i
        // Example: transition adds a value in [deltaMin, deltaMax]
        long long deltaMin = getMinDelta(arr[i]);
        long long deltaMax = getMaxDelta(arr[i]);
        
        minState += deltaMin;
        maxState += deltaMax;

        // 2. Intersect with step i's valid constraints [validLow, validHigh]
        // (For parentheses, validLow = 0, validHigh = INF)
        long long validLow = getValidLow(i);
        long long validHigh = getValidHigh(i);

        minState = max(minState, validLow);
        maxState = min(maxState, validHigh);

        // 3. If the valid range becomes empty, no valid path survives
        if (minState > maxState) return false;
    }

    // 4. Check if [minState, maxState] overlaps with [targetLow, targetHigh]
    return max(minState, (long long)targetLow) <= min(maxState, (long long)targetHigh);
}
```

### 🔑 Key Idea

Maintain a contiguous range of all reachable states:

- `minState` → Minimum reachable state.
- `maxState` → Maximum reachable state.
- Expand the range according to possible transitions.
- Intersect it with the valid constraints.
- If the range becomes empty, no valid path survives.

---

# 2️⃣ Pattern 2: Interval Coverage / Furthest Reach — `[currEnd, furthestEnd]`

## 🔍 When to Spot It

You are given intervals `[L, R]` (or jump distances) and asked for the **minimum number of intervals/steps needed to cover a continuous range `[0, Target]`**.

## 📚 Example Problems

- **LC 55** — Jump Game I (frequently reported in recent Infosys SP/DSE lists)
- **LC 45** — Jump Game II (frequently reported in recent Infosys SP/DSE lists)
- **LC 1326** — Minimum Number of Taps to Open to Water a Garden
- **LC 1024** — Video Stitching

## 💻 Generalized C++ Template

**Complexity:**
- Time: `O(N log N)`
- Space: `O(1)`

```cpp
// Minimum intervals from `intervals` needed to cover [0, target]
int minIntervalsToCover(vector<pair<int, int>>& intervals, int target) {
    // Sort by start point ascending; tie-break by end point descending
    sort(intervals.begin(), intervals.end(), [](const auto& a, const auto& b) {
        if (a.first != b.first) return a.first < b.first;
        return a.second > b.second;
    });

    int count = 0;
    int currEnd = 0;      // End of current covered range
    int furthest = 0;     // Furthest right endpoint reachable from intervals starting <= currEnd
    int i = 0, n = intervals.size();

    while (currEnd < target) {
        // Greedily pick the interval starting <= currEnd that stretches furthest right
        while (i < n && intervals[i].first <= currEnd) {
            furthest = max(furthest, intervals[i].second);
            i++;
        }

        // Gap detected: cannot extend coverage past currEnd
        if (furthest <= currEnd) return -1;

        currEnd = furthest;
        count++;
    }

    return count;
}
```

### 🔑 Key Idea

- Sort intervals by starting point ascending.
- For equal starting points, sort by ending point descending.
- Consider every interval that starts at or before `currEnd`.
- Among them, greedily choose the one that extends furthest.
- Update `currEnd` and increment the count.
- If no interval extends coverage, return `-1`.

---

# 3️⃣ Pattern 3: Non-Overlapping Selection & Sweep-Line — `[start, end]`

## 🔍 When to Spot It

You either need to:

1. **Maximize non-overlapping events**
   - Sort by end time.
2. **Find the maximum overlap / minimum resources needed at any instant**
   - Use sweep-line / two-pointer arrival-departure.

Example: **Minimum Platforms**, which appeared in November 2026 Infosys PYQ breakdowns.

## 📚 Example Problems

- **Minimum Platforms Required** — Trains / Buses arrival and departure
- **LC 435** — Non-overlapping Intervals (Minimum removals to make intervals disjoint)
- **LC 452** — Minimum Number of Arrows to Burst Balloons (Intersection of overlapping ranges)
- **LC 56** — Merge Intervals

---

## 💻 Generalized C++ Template A: Max Non-Overlapping / Min Arrows

**Complexity:**
- Time: `O(N log N)`

```cpp
int maxDisjointIntervals(vector<pair<int, int>>& intervals) {
    if (intervals.empty()) return 0;

    // Crucial: Sort by END time ascending
    sort(intervals.begin(), intervals.end(), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });

    int kept = 1;
    int lastEnd = intervals[0].second;

    for (int i = 1; i < (int)intervals.size(); ++i) {
        // Use >= for touching intervals [1,2] and [2,3] allowed; use > if strictly disjoint
        if (intervals[i].first >= lastEnd) {
            kept++;
            lastEnd = intervals[i].second;
        }
    }
    return kept; // Note: Min removals = intervals.size() - kept
}
```

### 🔑 Key Idea

- Sort by **end time ascending**.
- Select the interval that finishes earliest.
- Track the ending point of the most recently selected interval.
- Select the next compatible interval.
- Calculate minimum removals using:

```cpp
minRemovals = intervals.size() - kept;
```

---

## 💻 Generalized C++ Template B: Max Concurrent Overlap / Minimum Platforms

**Complexity:**
- Time: `O(N log N)`

```cpp
int minResourcesRequired(vector<int>& start, vector<int>& end) {
    sort(start.begin(), start.end());
    sort(end.begin(), end.end());

    int i = 0, j = 0, n = start.size();
    int active = 0, maxResources = 0;

    while (i < n && j < n) {
        // Use <= if an ending resource cannot be reused at the exact same timestamp
        if (start[i] <= end[j]) {
            active++;
            maxResources = max(maxResources, active);
            i++;
        } else {
            active--;
            j++;
        }
    }
    return maxResources;
}
```

### 🔑 Key Idea

- Sort arrival/start times separately.
- Sort departure/end times separately.
- Use two pointers `i` and `j`.
- Track the number of currently active resources.
- Update the maximum number of resources required.

---

# ⚡ Quick Cheat Sheet — Infosys OA Decision-Making

| Problem Goal | How to Sort | Variable(s) to Track |
|---|---|---|
| Check if valid state exists after `±` choices | No sort (scan left to right) | `[minState, maxState]` clamped to valid bounds |
| Cover `[0, Target]` with fewest intervals | Start ascending, end descending | `currEnd` and `furthest` reachable endpoint |
| Max disjoint intervals / Min removals / Min arrows | End ascending | `lastEnd` of the most recently selected interval |
| Merge overlapping intervals | Start ascending | Current merged `[mergedStart, mergedEnd]` |
| Min rooms / platforms / max overlap | Sort starts and ends separately | Two pointers `i`, `j` tracking active count |

---

# 🧠 Final Pattern Recognition Summary

| Pattern | Core Concept | Main Variables |
|---|---|---|
| 1️⃣ Reachable State Range | Expand + Intersect | `minState`, `maxState` |
| 2️⃣ Interval Coverage | Greedy Furthest Reach | `currEnd`, `furthest` |
| 3️⃣ Non-Overlapping Selection | Earliest Finishing Interval | `lastEnd`, `kept` |
| 3️⃣ Sweep-Line | Count Concurrent Overlaps | `i`, `j`, `active`, `maxResources` |

**Remember:** Identify what the range represents before choosing the greedy strategy:

- **Possible values/states?** → Reachable State Range.
- **Coverage of a continuous coordinate range?** → Interval Coverage / Furthest Reach.
- **Selecting compatible intervals?** → Non-Overlapping Selection.
- **Counting simultaneous activities/resources?** → Sweep-Line / Two Pointers.