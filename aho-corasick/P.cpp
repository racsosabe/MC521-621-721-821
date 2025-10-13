#include<bits/stdc++.h>
using namespace::std;

const int N = 100000 + 5;
const int SUML = 100000 + 5;
const int E = 26;

int n;
int nodes = 1;
int pat[SUML];
int suf[SUML];
int super[SUML];
int go[E][SUML];
vector<int> occ[N];

void insert(string &s, int idx) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    pat[pos] = idx;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        super[u] = ~pat[suf[u]] ? suf[u] : super[suf[u]];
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

void mark_patterns(int state, int ending) {
    if(state == 0) return;
    mark_patterns(super[state], ending);
    if(~pat[state]) {
        occ[pat[state]].emplace_back(ending);
    }
}

void process(string &s) {
    int state = 0;
    for(int i = 0; i < s.size(); i++) {
        int c = s[i] - 'a';
        state = go[c][state];
        mark_patterns(state, i);
    }
}

int solve(int idx, int k, int L) {
    if(occ[idx].size() < k) return -1;
    int res = INT_MAX;
    for(int i = 0; i + k - 1 < occ[idx].size(); i++) {
        res = min(res, occ[idx][i + k - 1] - occ[idx][i] + L);
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    string text;
    cin >> text;
    memset(pat, -1, sizeof pat);
    cin >> n;
    vector<int> K(n);
    vector<int> len(n);
    for(int i = 0; i < n; i++) {
        string s;
        cin >> K[i] >> s;
        len[i] = s.size();
        insert(s, i);
    }
    BFS();
    process(text);
    for(int i = 0; i < n; i++) {
        cout << solve(i, K[i], len[i]) << '\n';
    }
    return 0;
}