// Created by James at 2026/12/27 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/traffic-signal-color/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        if (timer > 30 && timer <= 90) return "Red";
        return "Invalid";
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int timer = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.trafficSignal(timer);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
