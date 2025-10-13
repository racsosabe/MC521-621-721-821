#include<bits/stdc++.h>
using namespace::std;

const int SUML = 200000 + 5;
const int E = 26;

int n;
int nodes;
int suf[SUML];
int cnt[SUML];
int go[E][SUML];

void add_node() {
    suf[nodes] = 0;
    cnt[nodes] = 0;
    for(int c = 0; c < E; c++) go[c][nodes] = 0;
    nodes++;
}

void insert(string &s) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) {   
            go[c][pos] = nodes;
            add_node();
        }
        pos = go[c][pos];
    }
    cnt[pos] += 1;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        cnt[u] += cnt[suf[u]];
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

vector<int> process_strings(string &text, int n, vector<string> &s) {
    nodes = 0;
    add_node();
    for(auto x : s) {
        insert(x);
    }
    BFS();
    vector<int> res(text.size());
    int pos = 0;
    for(int i = 0; i < text.size(); i++) {
        int c = text[i] - 'a';
        pos = go[c][pos];
        res[i] = cnt[pos];
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    string text;
    cin >> text;
    cin >> n;
    vector<string> s(n);
    for(int i = 0; i < n; i++) cin >> s[i];
    vector<int> prefixes = process_strings(text, n, s);
    reverse(text.begin(), text.end());
    for(auto &x : s) reverse(x.begin(), x.end());
    vector<int> suffixes = process_strings(text, n, s);
    reverse(suffixes.begin(), suffixes.end());
    long long res = 0;
    for(int i = 0; i + 1 < text.size(); i++) {
        int l = prefixes[i];
        int r = suffixes[i + 1];
        res += 1ll * l * r;
    }
    cout << res << endl;
    return 0;
}