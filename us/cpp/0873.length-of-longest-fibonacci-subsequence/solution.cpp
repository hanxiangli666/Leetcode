// Created by James at 2026/12/30 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/length-of-longest-fibonacci-subsequence/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int lenLongestFibSubseq(vector<int>& arr) {
        int n = arr.size(), ans = 0;
        // dp[j][k]：最后两个数是 arr[j]、arr[k] 的最长长度
        vector<vector<int>> dp(n, vector<int>(n, 2));
        for (int k = 2; k < n; k++) {
            // 两头往中间找 arr[i] + arr[j] == arr[k]
            int i = 0, j = k - 1;
            while (i < j) {
                int sum = arr[i] + arr[j];
                if (sum < arr[k]) {
                    i++;
                } else if (sum > arr[k]) {
                    j--;
                } else {
                    dp[j][k] = dp[i][j] + 1;
                    ans = max(ans, dp[j][k]);
                    i++;
                    j--;
                }
            }
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> arr = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.lenLongestFibSubseq(arr);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
