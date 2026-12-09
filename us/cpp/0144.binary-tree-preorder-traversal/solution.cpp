// Created by James at 2026/12/09 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/binary-tree-preorder-traversal/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // Traversal framework: record the node in the preorder position, then recurse
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> res;
        traverse(root, res);
        return res;
    }

private:
    void traverse(TreeNode* node, vector<int>& res) {
        if (!node) return;
        res.push_back(node->val);
        traverse(node->left, res);
        traverse(node->right, res);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.preorderTraversal(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
