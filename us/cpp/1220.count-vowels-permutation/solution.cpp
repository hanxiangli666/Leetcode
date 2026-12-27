// Created by James at 2026/12/27 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/count-vowels-permutation/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int countVowelPermutation(int n) {
        const long long MOD = 1000000007;
        // 五个数分别是：当前长度下，以 a、e、i、o、u 结尾的字符串个数。
        long long a = 1, e = 1, i = 1, o = 1, u = 1;
        for (int len = 2; len <= n; ++len) {
            // 把规则反过来看：这个字母前面可以是谁。
            long long na = (e + i + u) % MOD;  // e、i、u 后面能接 a
            long long ne = (a + i) % MOD;      // a、i 后面能接 e
            long long ni = (e + o) % MOD;      // e、o 后面能接 i
            long long no = i;                  // 只有 i 后面能接 o
            long long nu = (i + o) % MOD;      // i、o 后面能接 u
            a = na, e = ne, i = ni, o = no, u = nu;
        }
        return (a + e + i + o + u) % MOD;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.countVowelPermutation(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
