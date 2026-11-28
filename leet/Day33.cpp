//3947. Maximum Number of Items From Sale II
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = static_cast<int>(items.size());
        int max_factor = 0;
        long long global_min_price = 4e18;

        for (const auto& item : items) {
            max_factor = max(max_factor, item[0]);
            global_min_price = min(global_min_price, static_cast<long long>(item[1]));
        }

        // freq[f] = number of items with factor == f
        vector<long long> freq(max_factor + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }

        // mult_count[f] = total number of items whose factor is a multiple of f
        vector<long long> mult_count(max_factor + 1, 0);
        for (int f = 1; f <= max_factor; ++f) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= max_factor; m += f) {
                mult_count[f] += freq[m];
            }
        }

        // Each item i has `gain` bonus copies (each giving 1 bought + 1 free = 2 items)
        // pair<price, gain>
        vector<pair<long long, long long>> candidates;
        candidates.reserve(n);
        for (const auto& item : items) {
            int f = item[0];
            long long p = item[1];
            long long gain = mult_count[f] - 1;
            if (gain > 0 && p < 2 * global_min_price) {
                candidates.push_back({p, gain});
            }
        }

        sort(candidates.begin(), candidates.end());

        long long rem_budget = budget;
        long long total_items = rem_budget / global_min_price; // 0 bonus copies baseline
        long long bonus_items = 0;

        for (const auto& [price, gain] : candidates) {
            if (rem_budget < price) {
                break;
            }
            long long can_buy = min(gain, rem_budget / price);
            rem_budget -= can_buy * price;
            bonus_items += 2 * can_buy;

            total_items = max(total_items, bonus_items + (rem_budget / global_min_price));

            if (can_buy > 0) {
                long long alt_rem = rem_budget + price;
                long long alt_items = (bonus_items - 2) + (alt_rem / global_min_price);
                total_items = max(total_items, alt_items);
            }
        }

        return total_items;
    }
};
