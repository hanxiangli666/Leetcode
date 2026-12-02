// Created by James at 2026/12/01 20:22
// leetgo: 1.5.2
// https://leetcode.com/problems/check-completeness-of-a-binary-tree/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    bool isCompleteTree(TreeNode* root) {
        // 层序遍历时把空节点也放进队列：一旦见过空位，后面就不能再出现真节点
        queue<TreeNode*> q;
        q.push(root);
        bool seenNull = false;
        while (!q.empty()) {
            TreeNode* cur = q.front();
            q.pop();
            if (!cur) {
                seenNull = true;
                continue;
            }
            if (seenNull) return false;
            q.push(cur->left);
            q.push(cur->right);
        }
        return true;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.isCompleteTree(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
