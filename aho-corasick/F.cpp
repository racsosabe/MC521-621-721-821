#include<bits/stdc++.h>
using namespace::std;

const int N = 12 + 5;
const int MASK = 1 << 12;
const int SUML = 12 * 50 + 5;
const int E = 26;

int n;
int nodes = 1;
int suf[SUML];
int mask[SUML];
int go[E][SUML];
char par_char[SUML][MASK];
pair<int, int> par[SUML][MASK];

void insert(string &s, int idx) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'A';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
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

void print(int state, int cur_mask) {
    string res = "";
    while(state > 0) {
        res.push_back(par_char[state][cur_mask]);
        tie(state, cur_mask) = par[state][cur_mask];
    }
    reverse(res.begin(), res.end());
    cout << res << '\n';
}

void solve() {
    queue<pair<int, int>> Q;
    for(int i = 0; i < nodes; i++) {
        for(int j = 0; j < (1 << n); j++) {
            par[i][j] = make_pair(-1, -1);
        }
    }
    par[0][0] = make_pair(-2, -2);
    Q.emplace(0, 0);
    while(not Q.empty()) {
        int state, cur_mask;
        tie(state, cur_mask) = Q.front(); Q.pop();
        if(cur_mask + 1 == (1 << n)) {
            print(state, cur_mask);
            return;
        }
        for(int c = 0; c < E; c++) {
            int new_state = go[c][state];
            int new_mask = cur_mask | mask[new_state];
            if(~par[new_state][new_mask].first) continue;
            par_char[new_state][new_mask] = 'A' + c;
            par[new_state][new_mask] = make_pair(state, cur_mask);
            Q.emplace(new_state, new_mask);
        }
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s, i);
    }
    BFS();
    solve();
    return 0;
}