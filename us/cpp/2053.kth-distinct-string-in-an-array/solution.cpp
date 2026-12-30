// Created by James at 2026/12/30 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/kth-distinct-string-in-an-array/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string, int> cnt;
        for (const string& s : arr) cnt[s]++;

        // 按原来的顺序再走一遍，只数出现过一次的
        for (const string& s : arr) {
            if (cnt[s] == 1 && --k == 0) return s;
        }
        return "";
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<string> arr = LeetCodeIO::deserialize<vector<string>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.kthDistinct(arr, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
