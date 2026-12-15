// Created by James at 2026/12/15 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/serialize-and-deserialize-bst/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Codec {
    void preorder(TreeNode* node, string& out) {
        if (!node) return;
        out += to_string(node->val) + ',';
        preorder(node->left, out);
        preorder(node->right, out);
    }

    // BST 的前序不用记空节点：值的范围就能决定它属于哪棵子树
    TreeNode* build(const vector<int>& vals, int& pos, int lower, int upper) {
        if (pos == (int)vals.size() || vals[pos] < lower || vals[pos] > upper) return nullptr;
        int val = vals[pos++];
        TreeNode* node = new TreeNode(val);
        node->left = build(vals, pos, lower, val);
        node->right = build(vals, pos, val, upper);
        return node;
    }

public:
    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string out;
        preorder(root, out);
        return out;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        vector<int> vals;
        stringstream stream(data);
        string token;
        while (getline(stream, token, ',')) vals.push_back(stoi(token));
        int pos = 0;
        return build(vals, pos, INT_MIN, INT_MAX);
    }
};

// @lc code=end

// Warning: this is a manual question, the generated test code may be incorrect.
int main() {
	ios_base::sync_with_stdio(false);
	try {
		TreeNode* root = LeetCodeIO::deserialize<TreeNode*>(cin);

		Codec codec;
		auto res = codec.deserialize(codec.serialize(root));

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
