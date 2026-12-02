// Created by James at 2026/12/01 20:22
// leetgo: 1.5.2
// https://leetcode.com/problems/binary-tree-paths/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<string> binaryTreePaths(TreeNode* root) {
        vector<string> res;
        string path;
        dfs(root, path, res);
        return res;
    }

private:
    // 前序位置把当前节点接到路径上，叶子处收集，回溯时恢复路径长度
    void dfs(TreeNode* node, string& path, vector<string>& res) {
        if (!node) return;
        size_t len = path.size();
        if (!path.empty()) path += "->";
        path += to_string(node->val);
        if (!node->left && !node->right) {
            res.push_back(path);
        } else {
            dfs(node->left, path, res);
            dfs(node->right, path, res);
        }
        path.resize(len);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Solution obj;
		auto res = obj.binaryTreePaths(root);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
