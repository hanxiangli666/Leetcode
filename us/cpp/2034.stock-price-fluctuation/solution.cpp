// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/stock-price-fluctuation/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class StockPrice {
    unordered_map<int, int> priceAt;  // 时间戳 -> 当前正确价格
    multiset<int> prices;            // 所有正确价格，方便取最大最小
    int latest = 0;
public:
    StockPrice() {}

    void update(int timestamp, int price) {
        auto it = priceAt.find(timestamp);
        if (it != priceAt.end()) prices.erase(prices.find(it->second));  // 去掉被更正的旧价
        priceAt[timestamp] = price;
        prices.insert(price);
        latest = max(latest, timestamp);
    }

    int current() { return priceAt[latest]; }
    int maximum() { return *prices.rbegin(); }
    int minimum() { return *prices.begin(); }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<StockPrice> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "StockPrice", [&](const vector<string> &) {
				obj = make_unique<StockPrice>();
				output.push_back("null");
			} },
			{ "update", [&](const vector<string> &method_params) {
				int timestamp = LeetCodeIO::deserialize<int>(method_params, 0);
				int price = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->update(timestamp, price);
				output.push_back("null");
			} },
			{ "current", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->current()));
			} },
			{ "maximum", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->maximum()));
			} },
			{ "minimum", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->minimum()));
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
