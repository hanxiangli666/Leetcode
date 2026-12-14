// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/find-duplicate-subtrees/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    map<array<int, 3>, int> idOf; // (节点值, 左子树编号, 右子树编号) -> 子树编号
    unordered_map<int, int> seen; // 子树编号 -> 出现次数
    vector<TreeNode*> result;

    int encode(TreeNode* node) {
        if (!node) return 0;
        int left = encode(node->left);
        int right = encode(node->right);
        int id = idOf.try_emplace({node->val, left, right}, (int)idOf.size() + 1).first->second;
        if (++seen[id] == 2) result.push_back(node); // 只在第二次出现时记录，避免重复
        return id;
    }

public:
    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
        encode(root);
        return result;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.findDuplicateSubtrees(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
