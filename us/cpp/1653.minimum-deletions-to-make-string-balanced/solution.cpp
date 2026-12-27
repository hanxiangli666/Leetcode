// Created by James at 2026/12/27 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-deletions-to-make-string-balanced/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minimumDeletions(string s) {
        // countB：到目前为止有几个 'b'；del：让前面这段变平衡最少删几个。
        int countB = 0, del = 0;
        for (char c : s) {
            if (c == 'b') {
                ++countB;  // 'b' 放在末尾永远没问题，不用删
            } else {
                // 遇到 'a'：要么删掉它，要么留下它、把前面的 'b' 全删掉。
                del = min(del + 1, countB);
            }
        }
        return del;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.minimumDeletions(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
