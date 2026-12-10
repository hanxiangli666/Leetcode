// Created by James at 2026/12/10 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/reverse-string/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    void reverseString(vector<char>& s) {
        int left = 0, right = (int)s.size() - 1;
        while (left < right) swap(s[left++], s[right--]);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<char> s = LeetCodeIO::deserialize<vector<char>>(cin);

		Solution obj;
		obj.reverseString(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, s);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
