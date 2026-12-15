// Created by James at 2026/12/15 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/all-elements-in-two-binary-search-trees/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    void inorder(TreeNode* node, vector<int>& out) {
        if (!node) return;
        inorder(node->left, out);
        out.push_back(node->val);
        inorder(node->right, out);
    }

public:
    // 两棵 BST 各自中序得到有序数组，再像归并排序那样合并
    vector<int> getAllElements(TreeNode* root1, TreeNode* root2) {
        vector<int> a, b, merged;
        inorder(root1, a);
        inorder(root2, b);
        merged.reserve(a.size() + b.size());
        merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(merged));
        return merged;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root1 = LeetCodeIO::deserialize<TreeNode*>(cin);
		TreeNode* root2 = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.getAllElements(root1, root2);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
