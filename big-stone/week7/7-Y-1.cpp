//
// Created by 5600G on 2026-11-25.
//
#include <bits/stdc++.h>
using namespace std;

// a[i]: Number of matchsticks required to form digit 'i' (0 through 9)
// 0->6, 1->2, 2->5, 3->5, 4->4, 5->5, 6->6, 7->3, 8->7, 9->6
int a[10] = {6, 2, 5, 5, 4, 5, 6, 3, 7, 6}, t, n;

// dp[here]: Memoization table storing the smallest number (as a string)
//           that can be formed using 'here' matchsticks.
// MAX_STR: A 53-digit "infinity" string. Since n <= 100 and the cheapest digit takes 2 sticks,
//          any valid answer has at most 50 digits—so MAX_STR is guaranteed to lose any comparison.
string dp[104], MAX_STR = "11111111111111111111111111111111111111111111111111111";

// Custom numeric comparator for two positive numbers stored as strings:
// 1. Shorter length ALWAYS means a smaller number (e.g., "8" < "11").
// 2. If lengths are equal, standard lexicographical string comparison works (e.g., "108" < "180").
string get_min_str(string a, string b) {
    if (a.size() == b.size()) return (a < b ? a : b);
    if (a.size() < b.size()) return a;
    else return b;
}

// Greedy function to build the LARGEST number using 'here' matchsticks
string findMax(int here) {
    string ret = "";
    // If 'here' is odd (here & 1), place a '7' (3 sticks) at the front so the remaining
    // matchsticks become an even number, which can be completely filled with '1's.
    if (here & 1) {
        ret += '7';
        here -= 3;
    }
    // Fill all remaining pairs of matchsticks with '1' (2 sticks each) to maximize digit count
    while (here) {
        ret += '1';
        here -= 2;
    }
    return ret;
}

// Top-Down DP function to build the SMALLEST number using 'here' matchsticks
string findMin(int here) {
    // Base Case: 0 matchsticks remaining -> empty suffix
    if (here == 0) return "";

    // Memoization Check: If dp[here] was already calculated, return it immediately
    string &ret = dp[here];
    if (ret != MAX_STR) return ret;

    // Try placing every possible digit 'i' (0 to 9) as the next leading digit
    for (int i = 0; i <= 9; i++) {
        // Skip if digit 'i' needs more matchsticks than we have left
        if (here - a[i] < 0) continue;

        // Leading Zero Rule: When placing the very first digit (here == n), '0' is forbidden
        if (here == n && i == 0) continue;

        // Prepend digit 'i' to the smallest valid number formed with the remaining (here - a[i]) sticks
        ret = get_min_str(ret, to_string(i) + findMin(here - a[i]));
    }
    return ret;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> t;
    while (t--) {
        cin >> n;
        // Reset DP table for each test case (see explanation below for why!)
        fill(dp, dp + 104, MAX_STR);
        cout << findMin(n) << " " << findMax(n) << "\n";
    }
    return 0;
}