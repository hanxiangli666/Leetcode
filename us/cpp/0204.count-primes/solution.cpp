// Created by James at 2026/12/07 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/count-primes/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int countPrimes(int n) {
        if (n < 3) return 0;
        // sieve of Eratosthenes over [0, n)
        vector<bool> isPrime(n, true);
        isPrime[0] = isPrime[1] = false;
        for (long long i = 2; i * i < n; i++) {
            if (!isPrime[i]) continue;
            for (long long j = i * i; j < n; j += i) isPrime[j] = false;
        }
        return count(isPrime.begin(), isPrime.end(), true);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.countPrimes(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
