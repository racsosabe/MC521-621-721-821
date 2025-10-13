#include<bits/stdc++.h>
using namespace::std;

const int N = 1000000 + 5;
const int SUML = 1000000 + 5;
const int E = 26;

int n;
int res[N];
int nodes = 1;
int suf[SUML];
int cnt[SUML];
int go[E][SUML];
vector<int> order;

void insert(string &s, int idx) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    res[idx] = pos;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        order.emplace_back(u);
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

void process(string &s) {
    int state = 0;
    for(auto x : s) {
        int c = x - 'a';
        state = go[c][state];
        cnt[state] += 1;
    }
    reverse(order.begin(), order.end());
    for(int x : order) {
        if(x > 0) cnt[suf[x]] += cnt[x];
    }
    for(int i = 0; i < n; i++) res[i] = cnt[res[i]];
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
    string s;
    cin >> s;
    process(s);
    for(int i = 0; i < n; i++) {
        cout << res[i] << '\n';
    }
    return 0;
}