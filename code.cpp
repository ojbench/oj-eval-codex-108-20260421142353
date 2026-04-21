#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;
    struct Item { int p, w, v; };
    vector<Item> items(n);
    for (int i = 0; i < n; ++i) {
        cin >> items[i].p >> items[i].w >> items[i].v;
    }

    vector<long long> dp(m + 1, 0);

    for (const auto &it : items) {
        int c = it.p;
        int w = it.w;
        int v = it.v;
        if (w == 0) {
            if (v > 0 && c > 0) {
                long long add = 1LL * c * v;
                for (int j = 0; j <= m; ++j) dp[j] += add;
            }
            continue;
        }
        vector<long long> ndp = dp;
        for (int r = 0; r < w; ++r) {
            deque<int> dq;
            int T = (m - r >= 0) ? (m - r) / w : -1;
            auto get_g = [&](int t) {
                int j = r + t * w;
                return dp[j] - 1LL * t * v;
            };
            for (int t = 0; t <= T; ++t) {
                while (!dq.empty() && t - dq.front() > c) dq.pop_front();
                long long gt = get_g(t);
                while (!dq.empty()) {
                    long long gback = get_g(dq.back());
                    if (gback <= gt) dq.pop_back();
                    else break;
                }
                dq.push_back(t);
                int j = r + t * w;
                ndp[j] = max(ndp[j], get_g(dq.front()) + 1LL * t * v);
            }
        }
        dp.swap(ndp);
    }

    cout << dp[m] << '\n';
    return 0;
}
