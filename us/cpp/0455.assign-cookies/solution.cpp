// Created by James at 2026/12/11 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/assign-cookies/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 贪心：都排序，用尽量小的饼干喂当前胃口最小的孩子。
class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());
        int child = 0;
        for (int j = 0; j < (int)s.size() && child < (int)g.size(); j++) {
            if (s[j] >= g[child]) child++;
        }
        return child;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> g = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> s = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.findContentChildren(g, s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
