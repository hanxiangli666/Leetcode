// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/lfu-cache/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class LFUCache {
    int cap, minFreq = 0;
    unordered_map<int, pair<int, int>> kv;  // key -> {value, freq}
    unordered_map<int, list<int>> freqKeys;  // freq -> keys，头部是最新用过的
    unordered_map<int, list<int>::iterator> pos;

    void touch(int key) {
        int f = kv[key].second;
        freqKeys[f].erase(pos[key]);
        if (freqKeys[f].empty()) {
            freqKeys.erase(f);
            if (minFreq == f) minFreq++;
        }
        kv[key].second = f + 1;
        freqKeys[f + 1].push_front(key);
        pos[key] = freqKeys[f + 1].begin();
    }
public:
    LFUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        if (!kv.count(key)) return -1;
        touch(key);
        return kv[key].first;
    }

    void put(int key, int value) {
        if (cap == 0) return;
        if (kv.count(key)) {
            kv[key].first = value;
            touch(key);
            return;
        }
        if ((int)kv.size() == cap) {
            int old = freqKeys[minFreq].back();
            freqKeys[minFreq].pop_back();
            if (freqKeys[minFreq].empty()) freqKeys.erase(minFreq);
            kv.erase(old);
            pos.erase(old);
        }
        kv[key] = {value, 1};
        freqKeys[1].push_front(key);
        pos[key] = freqKeys[1].begin();
        minFreq = 1;  // 新 key 频率是 1，一定是最小频率
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<LFUCache> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "LFUCache", [&](const vector<string> &method_params) {
				int capacity = LeetCodeIO::deserialize<int>(method_params, 0);
				obj = make_unique<LFUCache>(capacity);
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
