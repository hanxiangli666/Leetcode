// Created by James at 2026/12/18 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/accounts-merge/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<int> parent;
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

    // 并查集合并账户：同一个邮箱出现在两个账户里，就把这两个账户连起来
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        unordered_map<string, int> owner;  // 邮箱 -> 第一次见到它的账户
        for (int i = 0; i < n; i++)
            for (int j = 1; j < (int)accounts[i].size(); j++) {
                auto& e = accounts[i][j];
                if (owner.count(e)) parent[find(i)] = find(owner[e]);
                else owner[e] = i;
            }
        unordered_map<int, set<string>> mails;
        for (auto& [e, i] : owner) mails[find(i)].insert(e);
        vector<vector<string>> res;
        for (auto& [r, st] : mails) {
            vector<string> acc = {accounts[r][0]};
            acc.insert(acc.end(), st.begin(), st.end());
            res.push_back(acc);
        }
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<string>> accounts = LeetCodeIO::deserialize<vector<vector<string>>>(cin);

		Solution obj;
		auto res = obj.accountsMerge(accounts);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
