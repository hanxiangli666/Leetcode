// Created by James at 2026/12/26 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/toggle-light-bulbs/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        // on[x]：编号 x 的灯现在亮不亮。按一次就取反。
        vector<bool> on(101, false);
        for (int x : bulbs) on[x] = !on[x];
        // 编号从小到大扫一遍，结果自然有序。
        vector<int> res;
        for (int x = 1; x <= 100; ++x) {
            if (on[x]) res.push_back(x);
        }
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> bulbs = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.toggleLightBulbs(bulbs);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
