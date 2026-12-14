// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-univalue-path/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    int longest = 0;

    // 返回从 node 向下、值全相同的单边最长路径（边数）
    int arm(TreeNode* node) {
        if (!node) return 0;
        int left = arm(node->left);
        int right = arm(node->right);
        left = node->left && node->left->val == node->val ? left + 1 : 0;
        right = node->right && node->right->val == node->val ? right + 1 : 0;
        longest = max(longest, left + right); // 在当前节点拐弯，左右两边相加
        return max(left, right);
    }

public:
    int longestUnivaluePath(TreeNode* root) {
        arm(root);
        return longest;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.longestUnivaluePath(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
