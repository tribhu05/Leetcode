
class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> parent(n);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        function<int(int)> find = [&](int x) {
            if (parent[x] != x)
                parent[x] = find(parent[x]);
            return parent[x];
        };

        for (auto p : pairs) {
            int a = find(p[0]);
            int b = find(p[1]);
            parent[a] = b;
        }

        vector<vector<int>> groups(n);

        for (int i = 0; i < n; i++)
            groups[find(i)].push_back(i);

        for (auto g : groups) {
            string chars = "";

            for (int i : g)
                chars += s[i];

            sort(chars.begin(), chars.end());

            for (int j = 0; j < g.size(); j++)
                s[g[j]] = chars[j];
        }

        return s;
    }
};
