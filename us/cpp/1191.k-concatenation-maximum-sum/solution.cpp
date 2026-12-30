// Created by James at 2026/12/30 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/k-concatenation-maximum-sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int kConcatenationMaxSum(vector<int>& arr, int k) {
        const long long MOD = 1e9 + 7;
        int n = arr.size();
        long long sum = 0, cur = 0, best = 0;
        for (int x : arr) sum += x;

        // 最多拼两份跑最大子数组和，跨接缝的情况就都包括了
        for (int i = 0; i < n * min(k, 2); i++) {
            cur = max(cur + arr[i % n], 0LL);
            best = max(best, cur);
        }

        // 总和为正时，中间的 k - 2 份全部塞进来只会更大
        if (k > 2 && sum > 0) best += sum * (k - 2);
        return best % MOD;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> arr = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.kConcatenationMaxSum(arr, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
