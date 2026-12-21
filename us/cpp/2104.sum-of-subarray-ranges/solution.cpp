// Created by James at 2026/12/20 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/sum-of-subarray-ranges/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 总和 = Σ(每个元素当最大值的次数 × 值) − Σ(当最小值的次数 × 值)，单调栈求左右边界
    long long subArrayRanges(vector<int>& nums) {
        return contrib(nums, true) - contrib(nums, false);
    }

private:
    long long contrib(const vector<int>& a, bool isMax) {
        int n = a.size();
        vector<int> left(n), right(n);
        stack<int> st;
        // 左边：严格「更大/更小」的停下；右边：「大于等于/小于等于」的停下，避免相等元素重复计数
        for (int i = 0; i < n; i++) {
            while (!st.empty() && (isMax ? a[st.top()] <= a[i] : a[st.top()] >= a[i])) st.pop();
            left[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
        while (!st.empty()) st.pop();
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && (isMax ? a[st.top()] < a[i] : a[st.top()] > a[i])) st.pop();
            right[i] = st.empty() ? n : st.top();
            st.push(i);
        }
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += (long long)a[i] * (i - left[i]) * (right[i] - i);
        }
        return sum;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.subArrayRanges(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
