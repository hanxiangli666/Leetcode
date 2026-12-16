// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/map-sum-pairs/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class MapSum {
    struct Node {
        Node* next[26] = {};
        int sum = 0;  // 经过这个节点的所有 key 的值之和
    };
    Node* root = new Node();
    unordered_map<string, int> vals;
public:
    MapSum() {}

    void insert(string key, int val) {
        int delta = val - vals[key];  // 覆盖旧值时只加差值
        vals[key] = val;
        Node* p = root;
        for (char c : key) {
            if (!p->next[c - 'a']) p->next[c - 'a'] = new Node();
            p = p->next[c - 'a'];
            p->sum += delta;
        }
    }

    int sum(string prefix) {
        Node* p = root;
        for (char c : prefix) {
            p = p->next[c - 'a'];
            if (!p) return 0;
        }
        return p->sum;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<MapSum> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "MapSum", [&](const vector<string> &) {
				obj = make_unique<MapSum>();
				output.push_back("null");
			} },
			{ "insert", [&](const vector<string> &method_params) {
				string key = LeetCodeIO::deserialize<string>(method_params, 0);
				int val = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->insert(key, val);
				output.push_back("null");
			} },
			{ "sum", [&](const vector<string> &method_params) {
				string prefix = LeetCodeIO::deserialize<string>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->sum(prefix)));
			} },
		};
		if (method_names.size() != params.size()) {
			throw LeetCodeIO::Error("method and parameter counts differ");
		}
		for (size_t i = 0; i < method_names.size(); ++i) {
			auto method_params = LeetCodeIO::split_array(params[i]);
			methods.at(method_names[i])(method_params);
		}
		cout << "\noutput: " << LeetCodeIO::join_array(output) << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
