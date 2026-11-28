
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0), gain(n + 1, 0);

        int minPrice = INT_MAX;

        for (auto& item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, item[1]);
        }

        // Count eligible free items for each factor
        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                gain[i] += freq[j];
            }
            gain[i]--;
        }

        // Sort items by price
        sort(items.begin(), items.end(),
             [](const auto& a, const auto& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;

        // Buy items that give one extra free item
        for (auto& item : items) {
            int factor = item[0];
            int price = item[1];

            if (2LL * minPrice <= price)
                break;

            long long take = min(
                (long long)gain[factor],
                (long long)budget / price
            );

            ans += 2 * take;
            budget -= take * price;
        }

        // Spend the remaining budget on the cheapest item
        ans += budget / minPrice;

        return ans;
    }
};
