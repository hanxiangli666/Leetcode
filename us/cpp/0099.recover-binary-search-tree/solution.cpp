// Created by James at 2026/12/15 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/recover-binary-search-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    TreeNode* prev = nullptr;   // 中序遍历的上一个节点
    TreeNode* first = nullptr;  // 第一个逆序对里较大的那个
    TreeNode* second = nullptr; // 最后一个逆序对里较小的那个

    void inorder(TreeNode* node) {
        if (!node) return;
        inorder(node->left);
        if (prev && prev->val > node->val) {
            if (!first) first = prev;
            second = node;
        }
        prev = node;
        inorder(node->right);
    }

public:
    void recoverTree(TreeNode* root) {
        inorder(root);
        swap(first->val, second->val);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		obj.recoverTree(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, root);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
