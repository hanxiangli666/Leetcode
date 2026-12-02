// Created by James at 2026/12/01 20:22
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-width-of-binary-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        // 给节点编号：左孩子 2i，右孩子 2i+1。每层先减去最左编号，防止编号越滚越大溢出
        unsigned long long best = 0;
        queue<pair<TreeNode*, unsigned long long>> q;
        q.push({root, 0});
        while (!q.empty()) {
            int n = q.size();
            unsigned long long first = q.front().second, last = first;
            for (int i = 0; i < n; ++i) {
                auto [node, id] = q.front();
                q.pop();
                id -= first;
                last = id;
                if (node->left) q.push({node->left, id * 2});
                if (node->right) q.push({node->right, id * 2 + 1});
            }
            best = max(best, last + 1);
        }
        return (int)best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.widthOfBinaryTree(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
