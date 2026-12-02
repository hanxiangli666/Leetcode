// Created by James at 2026/12/01 20:22
// leetgo: 1.5.2
// https://leetcode.com/problems/path-sum-iii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int pathSum(TreeNode* root, int targetSum) {
        cnt[0] = 1;  // 空前缀：让从根开始的路径也能被数到
        dfs(root, 0, targetSum);
        return res;
    }

private:
    unordered_map<long long, int> cnt;  // 根到当前路径上，各前缀和出现的次数
    int res = 0;

    void dfs(TreeNode* node, long long pre, int target) {
        if (!node) return;
        pre += node->val;  // 节点值可达 1e9，前缀和要用 long long
        auto it = cnt.find(pre - target);
        if (it != cnt.end()) res += it->second;
        cnt[pre]++;
        dfs(node->left, pre, target);
        dfs(node->right, pre, target);
        cnt[pre]--;  // 离开这个节点，撤销，别影响兄弟子树
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);
		int targetSum = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.pathSum(root, targetSum);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
