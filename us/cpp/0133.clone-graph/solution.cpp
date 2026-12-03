// Created by James at 2026/12/03 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/clone-graph/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// 本地用的 Node 定义（LeetCode 提交时由平台提供，不在 code 区内）。
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() : val(0) {}
    Node(int _val) : val(_val) {}
    Node(int _val, vector<Node*> _neighbors) : val(_val), neighbors(_neighbors) {}
};

// @lc code=begin

/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
};
*/

// 图的 DFS 遍历 + 哈希表“原节点 -> 克隆节点”：先建克隆再递归邻居，表兼作 visited，防止环上死循环。
class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (node == nullptr) return nullptr;
        auto it = cloned.find(node);
        if (it != cloned.end()) return it->second;
        Node* copy = new Node(node->val);
        cloned[node] = copy;
        for (Node* neighbor : node->neighbors) {
            copy->neighbors.push_back(cloneGraph(neighbor));
        }
        return copy;
    }

private:
    unordered_map<Node*, Node*> cloned;
};

// @lc code=end

// 本地入口：按邻接表建原图，克隆后检查没有复用原节点，再把克隆图按节点值输出成邻接表。
int main() {
    ios_base::sync_with_stdio(false);
    try {
        auto adjList = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
        vector<Node*> original;
        for (size_t i = 0; i < adjList.size(); ++i) original.push_back(new Node(static_cast<int>(i) + 1));
        for (size_t i = 0; i < adjList.size(); ++i) {
            for (int v : adjList[i]) original[i]->neighbors.push_back(original.at(v - 1));
        }
        unordered_set<Node*> originalNodes(original.begin(), original.end());

        Solution obj;
        Node* copy = obj.cloneGraph(original.empty() ? nullptr : original[0]);

        vector<vector<int>> output;
        if (copy != nullptr) {
            unordered_map<int, Node*> byVal;
            queue<Node*> q;
            q.push(copy);
            byVal[copy->val] = copy;
            while (!q.empty()) {
                Node* node = q.front();
                q.pop();
                if (originalNodes.count(node)) throw runtime_error("clone reuses an original node");
                for (Node* nb : node->neighbors) {
                    auto it = byVal.find(nb->val);
                    if (it == byVal.end()) {
                        byVal[nb->val] = nb;
                        q.push(nb);
                    } else if (it->second != nb) {
                        throw runtime_error("two clone nodes share one value");
                    }
                }
            }
            output.resize(byVal.size());
            for (auto& [val, node] : byVal) {
                for (Node* nb : node->neighbors) output.at(val - 1).push_back(nb->val);
            }
        }
        stringstream out_stream;
        LeetCodeIO::print(out_stream, output);
        cout << "\noutput: " << out_stream.rdbuf() << '\n';
    } catch (const exception &error) {
        cerr << "error: " << error.what() << '\n';
        return 2;
    }
    return 0;
}
