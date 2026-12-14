// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/delete-nodes-and-return-forest/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    unordered_set<int> doomed;
    vector<TreeNode*> forest;

    // 返回处理后的子树根；自己被删就返回空，让父节点断开
    TreeNode* prune(TreeNode* node, bool isRoot) {
        if (!node) return nullptr;
        bool removed = doomed.count(node->val) > 0;
        if (isRoot && !removed) forest.push_back(node);
        node->left = prune(node->left, removed); // 父节点被删，孩子就成为新的根
        node->right = prune(node->right, removed);
        return removed ? nullptr : node;
    }

public:
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        doomed.insert(to_delete.begin(), to_delete.end());
        prune(root, true);
        return forest;
    }
};

// @lc code=end

// Warning: this is a manual question, the generated test code may be incorrect.
int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);
		vector<int> to_delete = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.delNodes(root, to_delete);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
