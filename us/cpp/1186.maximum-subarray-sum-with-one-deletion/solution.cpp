// Created by James at 2026/12/30 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-subarray-sum-with-one-deletion/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maximumSum(vector<int>& arr) {
        // keep：以当前数结尾、一个都没删的最大和
        // del：到当前数为止、已经删掉一个的最大和
        int keep = arr[0], del = -1e9, ans = arr[0];
        for (int i = 1; i < (int)arr.size(); i++) {
            // 以前删过就接上当前数；没删过就把当前数删掉
            del = max(del + arr[i], keep);
            keep = max(keep, 0) + arr[i];
            ans = max({ans, keep, del});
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
		auto res = obj.maximumSum(arr);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
