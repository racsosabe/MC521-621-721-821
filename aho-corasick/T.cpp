#include<bits/stdc++.h>
using namespace::std;

const int K = 500 + 5;
const int MOD = 1e9 + 7;
const int N = 200 + 5;
const int SUML = 200 + 5;
const int E = 20;

int n;
int m;
int k;
vector<int> v;
int nodes = 1;
int suf[SUML];
int sum[SUML];
int go[E][SUML];
bool vis[2][2][N][SUML][K];
int memo[2][2][N][SUML][K];

void insert(vector<int> &s, int cost) {
    int pos = 0;
    for(auto x : s) {
        int c = x;
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    sum[pos] += cost;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        sum[u] += sum[suf[u]];
        for(int c = 0; c < m; c++) {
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

vector<int> read_vector(bool reversed) {
    int len;
    cin >> len;
    vector<int> res(len);
    if(reversed) {
        for(int i = len - 1; i >= 0; i--) cin >> res[i];
    }
    else {
        for(int i = 0; i < len; i++) cin >> res[i];
    }
    return res;
}

void reduce_one(vector<int> &a) {
    a[0]--;
    for(int i = 0; i < a.size(); i++) {
        if(a[i] < 0) {
            a[i + 1] -= 1;
            a[i] += m;
        }
    }
    while(a.size() > 1 and a.back() == 0) a.pop_back();
}

int DP(int pos, int state, int left, int menor, int started) {
    if(left < 0) return 0;
    if(pos == v.size()) return started;
    if(vis[menor][started][pos][state][left]) return memo[menor][started][pos][state][left];
    int res = 0;
    int limit = menor ? m - 1 : v[pos];
    for(int c = 0; c <= limit; c++) {
        int new_started = started | (c > 0);
        int new_state = new_started ? go[c][state] : 0;
        res += DP(pos + 1, new_state, left - sum[new_state], menor | (c < v[pos]), new_started);
        if(res >= MOD) res -= MOD;
    }
    vis[menor][started][pos][state][left] = true;
    return memo[menor][started][pos][state][left] = res;
}

int f(vector<int> &a) {
    v = a;
    reverse(v.begin(), v.end());
    memset(vis, 0, sizeof vis);
    return DP(0, 0, k, 0, 0);
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n >> m >> k;
    vector<int> l = read_vector(true);
    vector<int> r = read_vector(true);
    reduce_one(l);
    for(int i = 0; i < n; i++) {
        vector<int> s = read_vector(false);
        int x;
        cin >> x;
        insert(s, x);
    }
    BFS();
    cout << (f(r) + MOD - f(l)) % MOD << '\n';
    return 0;
}