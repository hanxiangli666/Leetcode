// Created by James at 2026/12/01 20:22
// leetgo: 1.5.2
// https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for (int i = 0; i < (int)inorder.size(); ++i) pos[inorder[i]] = i;
        return build(preorder, 0, preorder.size() - 1, 0);
    }

private:
    unordered_map<int, int> pos;  // 值 -> 在中序里的下标

    // 前序区间 [pl, pr]，对应中序区间从 il 开始
    TreeNode* build(vector<int>& pre, int pl, int pr, int il) {
        if (pl > pr) return nullptr;
        int rootVal = pre[pl];
        int k = pos[rootVal];
        int leftSize = k - il;
        TreeNode* root = new TreeNode(rootVal);
        root->left = build(pre, pl + 1, pl + leftSize, il);
        root->right = build(pre, pl + leftSize + 1, pr, k + 1);
        return root;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> preorder = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> inorder = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.buildTree(preorder, inorder);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
