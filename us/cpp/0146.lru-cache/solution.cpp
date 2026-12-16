// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/lru-cache/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class LRUCache {
    int cap;
    list<pair<int, int>> lst;  // 头部 = 最近用过，尾部 = 最久没用
    unordered_map<int, list<pair<int, int>>::iterator> pos;
public:
    LRUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        auto it = pos.find(key);
        if (it == pos.end()) return -1;
        lst.splice(lst.begin(), lst, it->second);  // 提到最前
        return it->second->second;
    }

    void put(int key, int value) {
        auto it = pos.find(key);
        if (it != pos.end()) {
            it->second->second = value;
            lst.splice(lst.begin(), lst, it->second);
            return;
        }
        if ((int)lst.size() == cap) {  // 淘汰最久没用的
            pos.erase(lst.back().first);
            lst.pop_back();
        }
        lst.emplace_front(key, value);
        pos[key] = lst.begin();
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<LRUCache> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "LRUCache", [&](const vector<string> &method_params) {
				int capacity = LeetCodeIO::deserialize<int>(method_params, 0);
				obj = make_unique<LRUCache>(capacity);
				output.push_back("null");
			} },
			{ "get", [&](const vector<string> &method_params) {
				int key = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->get(key)));
			} },
			{ "put", [&](const vector<string> &method_params) {
				int key = LeetCodeIO::deserialize<int>(method_params, 0);
				int value = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->put(key, value);
				output.push_back("null");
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
