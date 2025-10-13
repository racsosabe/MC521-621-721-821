#include<bits/stdc++.h>
using namespace::std;

const int MOD = 20090717;
const int L = 25 + 5;
const int N = 10 + 5;
const int MASK = 1 << 10;
const int SUML = 10 * 10 + 5;
const int E = 26;

int n;
int m;
int k;
int nodes;
int suf[SUML];
int mask[SUML];
int go[E][SUML];
bool vis[L][SUML][MASK];
int memo[L][SUML][MASK];

void add_node() {
    mask[nodes] = 0;
    suf[nodes] = 0;
    for(int c = 0; c < E; c++) go[c][nodes] = 0;
    nodes++;
}

void insert(string &s, int idx) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) {
            go[c][pos] = nodes;
            add_node();
        }
        pos = go[c][pos];
    }
    mask[pos] |= 1 << idx;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        mask[u] |= mask[suf[u]];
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

int DP(int pos, int state, int cur_mask) {
    if(pos == n) return __builtin_popcount(cur_mask) >= k;
    if(vis[pos][state][cur_mask]) return memo[pos][state][cur_mask];
    int res = 0;
    for(int c = 0; c < E; c++) {
        int new_state = go[c][state];
        int new_mask = cur_mask | mask[new_state];
        res += DP(pos + 1, new_state, new_mask);
        if(res >= MOD) res -= MOD;
    }
    vis[pos][state][cur_mask] = true;
    return memo[pos][state][cur_mask] = res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int t;
    cin >> t;
    while(t--) {
        cin >> n >> m >> k;
        nodes = 0;
        add_node();
        for(int i = 0; i < m; i++) {
            string s;
            cin >> s;
            insert(s, i);
        }
        BFS();
        memset(vis, 0, sizeof vis);
        cout << DP(0, 0, 0) << '\n';
    }
    return 0;
}