#include<bits/stdc++.h>
using namespace::std;

const int N = 1000000 + 5;
const int SUML = 1000000 + 5;
const int E = 26;

int n;
int len[N];
int res[N];
int L[SUML];
int R[SUML];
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
        L[u] = R[u] = -1;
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
    for(int i = 0; i < s.size(); i++) {
        int c = s[i] - 'a';
        state = go[c][state];
        if(L[state] == -1) {
            L[state] = i;
        }
        R[state] = i;
    }
    reverse(order.begin(), order.end());
    for(int x : order) {
        if(x > 0 and ~L[x]) {
            if(L[suf[x]] == -1) L[suf[x]] = L[x];
            else L[suf[x]] = min(L[suf[x]], L[x]);

            if(R[suf[x]] == -1) R[suf[x]] = R[x];
            else R[suf[x]] = max(R[suf[x]], R[x]);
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
        len[i] = s.size();
    }
    BFS();
    string s;
    cin >> s;
    process(s);
    for(int i = 0; i < n; i++) {
        int l = ~L[res[i]] ? L[res[i]] - len[i] + 1 : -1;
        int r = ~R[res[i]] ? R[res[i]] - len[i] + 1 : -1;
        cout << l << " " << r << '\n';
    }
    return 0;
}