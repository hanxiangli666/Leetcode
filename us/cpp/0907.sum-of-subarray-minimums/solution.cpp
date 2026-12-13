// Created by James at 2026/12/13 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/sum-of-subarray-minimums/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 算每个数当最小值的子数组有多少个：左边能伸几格 × 右边能伸几格 × 它自己。
// 左边遇到相等的继续伸、右边遇到相等的就停，重复值不会多算。
class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        const long long MOD = 1000000007;
        int n = arr.size();
        long long total = 0;
        vector<int> st;
        for (int i = 0; i <= n; i++) {
            while (!st.empty() && (i == n || arr[st.back()] >= arr[i])) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                total = (total + (long long)arr[mid] * (mid - left) % MOD * (i - mid)) % MOD;
            }
            st.push_back(i);
        }
        return total;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> arr = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.sumSubarrayMins(arr);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
