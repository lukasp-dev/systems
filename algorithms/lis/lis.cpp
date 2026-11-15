// Longest Increasing Subsequence (strictly increasing)
//   1) O(n^2)      DP
//   2) O(n log n)  tails[] + lower_bound, with sequence reconstruction
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

// dp[i] = length of LIS ending at i
int lis_n2(const vector<int>& a) {
    int n = a.size(), best = 0;
    vector<int> dp(n, 1);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j)
            if (a[j] < a[i]) dp[i] = max(dp[i], dp[j] + 1);
        best = max(best, dp[i]);
    }
    return best;
}

// tails[k] = smallest possible last value of an increasing subsequence of length k+1.
// tails is always sorted, so binary search finds where a[i] belongs.
// strictly increasing -> lower_bound (first >= x); non-decreasing -> upper_bound.
vector<int> lis_nlogn(const vector<int>& a) {
    int n = a.size();
    vector<int> tails;        // values
    vector<int> tailIdx;      // index in a of tails[k]
    vector<int> prev(n, -1);  // predecessor index, for reconstruction

    for (int i = 0; i < n; ++i) {
        int k = lower_bound(tails.begin(), tails.end(), a[i]) - tails.begin();
        if (k == (int)tails.size()) {
            tails.push_back(a[i]);
            tailIdx.push_back(i);
        } else {
            tails[k] = a[i];
            tailIdx[k] = i;
        }
        prev[i] = (k > 0) ? tailIdx[k - 1] : -1;
    }

    vector<int> seq;
    for (int i = tailIdx.empty() ? -1 : tailIdx.back(); i != -1; i = prev[i])
        seq.push_back(a[i]);
    reverse(seq.begin(), seq.end());
    return seq;
}

int main() {
    vector<int> a = {10, 9, 2, 5, 3, 7, 101, 18};
    cout << "O(n^2) length   : " << lis_n2(a) << "\n";

    vector<int> seq = lis_nlogn(a);
    cout << "O(n log n) length: " << seq.size() << "\nsequence        :";
    for (int x : seq) cout << ' ' << x;
    cout << "\n";
    return 0;
}
