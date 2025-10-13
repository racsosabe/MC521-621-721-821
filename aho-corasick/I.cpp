#include<bits/stdc++.h>
using namespace::std;

const int N = 100 + 5;
const int SUML = 100 * 100 + 5;
const int E = 26;
const long long inf = 1e18 + 10;

int n;
int l;
bool res[N];
int nodes = 1;
int suf[SUML];
int super[SUML];
int go[E][SUML];
int contains[SUML];
bool vis[2][N][SUML];
long long memo[2][N][SUML];

void insert(string &s) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    contains[pos] = 1;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        contains[u] |= contains[suf[u]];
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

long long DP(int pos, int state, int valid) {
    if(pos == l) {
        return valid;
    }
    if(vis[valid][pos][state]) return memo[valid][pos][state];
    long long res = 0;
    for(int c = 0; c < E; c++) {
        int new_state = go[c][state];
        int new_valid = valid | contains[new_state];
        res += DP(pos + 1, new_state, new_valid);
        if(res > inf) res = inf;
    }
    vis[valid][pos][state] = true;
    return memo[valid][pos][state] = res;
}

void get_kth(long long k, int pos, int state, int valid) {
    if(DP(pos, state, valid) < k) {
        cout << "unnamed baby :(" << '\n';
        return;
    }
    if(pos == l) {
        cout << '\n';
        return;
    }
    long long sum = 0;
    for(int c = 0; c < E; c++) {
        int new_state = go[c][state];
        int new_valid = valid | contains[new_state];
        if(sum + DP(pos + 1, new_state, new_valid) >= k) {
            cout << char('a' + c);
            get_kth(k - sum, pos + 1, new_state, new_valid);
            return;
        }
        sum += DP(pos + 1, new_state, new_valid);
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    long long k;
    cin >> l >> k >> n;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s);
    }
    BFS();
    get_kth(k, 0, 0, 0);
    return 0;
}