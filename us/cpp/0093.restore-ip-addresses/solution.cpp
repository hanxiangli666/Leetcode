// Created by James at 2026/12/05 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/restore-ip-addresses/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    vector<string> res;
    vector<string> path;

    // a segment is valid if it is 1-3 digits, has no leading zero, and is <= 255
    bool valid(const string& s, int l, int r) {
        int len = r - l + 1;
        if (len < 1 || len > 3) return false;
        if (s[l] == '0' && len > 1) return false;
        int v = stoi(s.substr(l, len));
        return v <= 255;
    }

    void backtrack(const string& s, int start) {
        if (path.size() == 4) {
            if (start == (int)s.size()) {
                res.push_back(path[0] + "." + path[1] + "." + path[2] + "." + path[3]);
            }
            return;
        }
        for (int end = start; end < (int)s.size() && end < start + 3; end++) {
            if (!valid(s, start, end)) continue;
            path.push_back(s.substr(start, end - start + 1));
            backtrack(s, end + 1);
            path.pop_back();
        }
    }

public:
    vector<string> restoreIpAddresses(string s) {
        if (s.size() < 4 || s.size() > 12) return {};
        backtrack(s, 0);
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.restoreIpAddresses(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
