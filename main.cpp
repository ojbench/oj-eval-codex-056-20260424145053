#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    set<pair<int,int>> S; // store intervals [l,r], sorted by l then r
    for (int i = 0; i < n; ++i) {
        char op;
        cin >> op;
        if (op == 'A') {
            int l, r;
            cin >> l >> r;

            // find iterator to first interval with start >= l
            auto it = S.lower_bound({l, numeric_limits<int>::min()});
            // possibly include previous interval if it overlaps
            if (it != S.begin()) {
                auto pit = prev(it);
                if (pit->second >= l) it = pit;
            }

            // collect the range of overlapping intervals: start <= r
            int removed = 0;
            auto jt = it;
            while (jt != S.end() && jt->first <= r) {
                ++removed;
                ++jt;
            }
            // erase them
            if (removed > 0) {
                S.erase(it, jt);
            }

            // insert the new mandatory class interval
            S.insert({l, r});
            cout << removed << '\n';
        } else if (op == 'B') {
            cout << S.size() << '\n';
        } else {
            // Unknown op; try to consume rest of line to stay in sync
            string rest;
            getline(cin, rest);
            cout << 0 << '\n';
        }
    }
    return 0;
}

