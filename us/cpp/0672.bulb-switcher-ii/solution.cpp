// Created by James at 2026/12/25 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/bulb-switcher-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int flipLights(int n, int presses) {
        // 同一个按钮按两次等于没按，只看每个按钮按了奇数次还是偶数次，共 16 种组合。
        // 第 1、2、3 个灯的状态能推出其余所有灯，所以只看前 min(n, 3) 个。
        int bulbs = min(n, 3);
        unordered_set<int> states;
        for (int mask = 0; mask < 16; ++mask) {
            int used = __builtin_popcount(mask);
            // 剩下的次数必须能两两抵消。
            if (used > presses || (presses - used) % 2 != 0) continue;
            int state = 0;
            for (int i = 1; i <= bulbs; ++i) {
                int flips = 0;
                if (mask & 1) flips++;
                if ((mask & 2) && i % 2 == 0) flips++;
                if ((mask & 4) && i % 2 == 1) flips++;
                if ((mask & 8) && i % 3 == 1) flips++;
                if (flips % 2 == 0) state |= 1 << i;
            }
            states.insert(state);
        }
        return states.size();
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		int presses = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.flipLights(n, presses);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
