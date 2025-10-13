#include<bits/stdc++.h>
using namespace::std;

const int N = 100000 + 5;
const int SUML = 100000 + 5;
const int E = 26;

int n;
int q;
string s[N];
int L[SUML];
int nodes = 1;
int suf[SUML];
int cnt[SUML];
int super[SUML];
int go[E][SUML];
long long res[N];
vector<int> pat[SUML];
vector<pair<int, int>> Q[N];

void insert(string &s, int idx) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    pat[pos].emplace_back(idx);
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        super[u] = not pat[suf[u]].empty() ? suf[u] : super[suf[u]];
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

void solve() {
    vector<int> marked;
    for(int i = 1; i <= n; i++) {
        if(Q[i].empty()) continue;
        marked.clear();
        int pos = 0;
        for(auto x : s[i]) {
            int c = x - 'a';
            pos = go[c][pos];
            for(int state = pos; state > 0; state = super[state]) {
                if(not pat[state].empty()) {
                    if(cnt[state] == 0) marked.emplace_back(state);
                    cnt[state]++;
                }
            }
        }
        sort(Q[i].begin(), Q[i].end());
        long long sum = 0;
        for(auto e : Q[i]) {
            int at, idx;
            tie(at, idx) = e;
            for(auto x : marked) {
                int new_L = upper_bound(pat[x].begin() + L[x], pat[x].end(), at) - pat[x].begin();
                sum += 1ll * (new_L - L[x]) * cnt[x];
                L[x] = new_L;
            }
            if(idx < 0) res[-idx] -= sum;
            else res[idx] += sum;
        }
        for(auto x : marked) {
            cnt[x] = 0;
            L[x] = 0;
        }
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n >> q;
    for(int i = 1; i <= n; i++) {
        cin >> s[i];
        insert(s[i], i);
    }
    BFS();
    for(int i = 1; i <= q; i++) {
        int l, r, k;
        cin >> l >> r >> k;
        Q[k].emplace_back(l - 1, -i);
        Q[k].emplace_back(r, i);
    }
    solve();
    for(int i = 1; i <= q; i++) {
        cout << res[i] << '\n';
    }
    return 0;
}