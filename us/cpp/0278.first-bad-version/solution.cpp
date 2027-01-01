// Created by James at 2027/01/01 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/first-bad-version/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// 本地测试用的判题接口，平台上由 LeetCode 提供
static int firstBad;
bool isBadVersion(int version) { return version >= firstBad; }

// @lc code=begin

// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1, right = n;
        // 第一个坏版本始终在 [left, right] 里
        while (left < right) {
            int mid = left + (right - left) / 2;   // 不写 (left + right) / 2，避免加爆 int
            if (isBadVersion(mid)) {
                right = mid;        // mid 是坏的，它自己可能就是第一个
            } else {
                left = mid + 1;     // mid 是好的，第一个坏的一定在它右边
            }
        }
        return left;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		int bad = LeetCodeIO::deserialize<int>(cin);

		firstBad = bad;
		Solution obj;
		auto res = obj.firstBadVersion(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
