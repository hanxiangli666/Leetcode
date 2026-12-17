// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/design-hashmap/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class MyHashMap {
    static const int B = 10007;               // number of buckets (prime)
    vector<list<pair<int, int>>> table;       // separate chaining
public:
    MyHashMap() : table(B) {}

    void put(int key, int value) {
        auto& bucket = table[key % B];
        for (auto& kv : bucket)
            if (kv.first == key) { kv.second = value; return; }
        bucket.emplace_back(key, value);
    }

    int get(int key) {
        for (auto& kv : table[key % B])
            if (kv.first == key) return kv.second;
        return -1;
    }

    void remove(int key) {
        auto& bucket = table[key % B];
        for (auto it = bucket.begin(); it != bucket.end(); ++it)
            if (it->first == key) { bucket.erase(it); return; }
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<MyHashMap> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "MyHashMap", [&](const vector<string> &) {
				obj = make_unique<MyHashMap>();
				output.push_back("null");
			} },
			{ "put", [&](const vector<string> &method_params) {
				int key = LeetCodeIO::deserialize<int>(method_params, 0);
				int value = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->put(key, value);
				output.push_back("null");
			} },
			{ "get", [&](const vector<string> &method_params) {
				int key = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->get(key)));
			} },
			{ "remove", [&](const vector<string> &method_params) {
				int key = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->remove(key);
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
