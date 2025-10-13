#include<bits/stdc++.h>
using namespace::std;

const int N = 300000 + 5;
const int SUML = 300000 + 5;
const int E = 26;

int n;
int a[N];
int nodes = 1;
int suf[SUML];
int super[SUML];
int go[E][SUML];
int position[N];
multiset<int> values[SUML];

void insert(string &s, int idx) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    values[pos].emplace(0);
    position[idx] = pos;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        super[u] = not values[suf[u]].empty() ? suf[u] : super[suf[u]];
        for(int c = 0; c < E; c++) {
            if(go[c][u]) {
                int v = go[c][u];
                suf[v] = u == 0 ? 0 : go[c][suf[u]];
                Q.emplace(v);
            }
            else {
                go[c][u] = u == 0 ? 0 : go[c][suf[u]];
            }
        }
    }
}

void update(int idx, int x) {
    values[position[idx]].erase(values[position[idx]].find(a[idx]));
    values[position[idx]].emplace(x);
    a[idx] = x;
}

int compute(int u) {
    int res = -1;
    while(u > 0) {
        res = max(res, values[u].empty() ? -1 : *values[u].rbegin());
        u = super[u];
    }
    return res;
}

int solve(string &s) {
    int pos = 0;
    int res = -1;
    for(auto x : s) {
        int c = x - 'a';
        pos = go[c][pos];
        res = max(res, compute(pos));
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int q;
    cin >> n >> q;
    for(int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        insert(s, i);
    }
    BFS();
    while(q--) {
        int op;
        cin >> op;
        if(op == 1) {
            int idx, x;
            cin >> idx >> x;
            update(idx, x);
        }
        else {
            string s;
            cin >> s;
            cout << solve(s) << '\n';
        }
    }
    return 0;
}