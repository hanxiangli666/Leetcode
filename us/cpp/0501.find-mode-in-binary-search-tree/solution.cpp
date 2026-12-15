// Created by James at 2026/12/15 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/find-mode-in-binary-search-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    TreeNode* prev = nullptr;
    int count = 0, best = 0; // 当前值连续出现的次数、目前最高次数
    vector<int> modes;

    void inorder(TreeNode* node) {
        if (!node) return;
        inorder(node->left);
        count = prev && prev->val == node->val ? count + 1 : 1; // 中序下相同的值挨在一起
        if (count > best) {
            best = count;
            modes = {node->val};
        } else if (count == best) {
            modes.push_back(node->val);
        }
        prev = node;
        inorder(node->right);
    }

public:
    vector<int> findMode(TreeNode* root) {
        inorder(root);
        return modes;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.findMode(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
