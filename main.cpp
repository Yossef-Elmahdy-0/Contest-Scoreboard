#include <bits/stdc++.h>
#define ll long long
#define endl "\n"
#define First_Jo ios_base::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree<long long,
    null_type,
    less_equal<long long>,
    rb_tree_tag,
    tree_order_statistics_node_update> ordered_set;
// priority_queue<int,vector<int>,greater<int>>;
//priority_queue<student, vector<student>, decltype(&preceed)> pq(preceed);
//vector<vector<int>> v(n, vector<int>(m));
// fixed << setprecision(9)
//if (s.find(sub) != string::npos)
/**********************************************/
// freopen("input.txt", "r", stdin);
// freopen("output.txt", "w", stdout);
/*********************************************/

// order_of_key(k) : It returns to the number of items that are strictly smaller than our item k in O(logn) tme.
// find_by_order(k): It returns to an iterator to the kth element (counting from zero) in the set in O(logn) tme

/***********************************************************/


bool squre(ll x) {
    ll y = sqrt(x);
    return (y * y) == x;
}

auto cnt(ll x) {
    ll cnt = 0;
    while (x > 0) {
        cnt++;
        x /= 2;
    }
    return cnt;
}

string ask(int x) {
    cout << x << endl;
    cout.flush();
    string rt;
    cin >> rt;
    return rt;
}

/******************************************/
string to_low(string s) {
    for (int i = 0; i < s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] += 32;
        }
    }
    return s;
}

string to_upp(string s) {
    for (int i = 0; i < s.size(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] -= 32;
        }
    }
    return s;
}

/***************************************/
bool prime(ll x) {
    if (x < 2) return false;
    if (x == 2) return true;
    if (x % 2 == 0) return false;

    for (ll i = 3; i * i <= x; i += 2) {
        if (x % i == 0)
            return false;
    }
    return true;
}

/*******************Bits***************/
bool IspowerofTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

void decToBinary(int n) {
    if (n == 0) {
        cout << 0;
        return;
    }
    int binaryNum[32];
    int i = 0;
    while (n > 0) {
        binaryNum[i] = n % 2;
        n /= 2;
        i++;
    }
    for (int j = i - 1; j >= 0; j--)
        cout << binaryNum[j];
}

int CountBits1(int n) {
    int counter = 0;
    while (n) {
        counter++;
        n &= (n - 1);
    }
    return counter;
}

ll setBit(ll num, int idx, bool val) {
    return val ? (num | (1LL << idx)) : (num & ~(1LL << idx));
}

bool getBit(ll num, int idx) {
    return ((num >> idx) & 1);
}

/******************************************/
const double EPS = 1e-9;
ll const mod = 1e9 + 7;
const int N = 200000 + 5;
const double PI = acos(-1);
const int X = 1e8;
char Visit[N / 8 + 1];
vector<bool>V(16,true);
struct pos {
    ll b;
    int ind;
};

bool preceed(pos x , pos y) {
    return x.b > y.b;
}

void line(int m) {
    cout << "+--------+";
    for (int j = 0; j < m; j++) cout << "------+";
    cout << "\n";
}

int main() {
    int n, m, s;
    cin >> n >> m >> s;

    vector<vector<ll>> wrong(n + 1, vector<ll>(m + 1, 0));
    vector<vector<bool>> solved(n + 1, vector<bool>(m + 1, false));

    while (s--) {
        int id, prob;
        string ver;
        cin >> id >> prob >> ver;
        if (solved[id][prob]) continue;
        if (ver == "AC") solved[id][prob] = true;
        else wrong[id][prob]++;
    }

    cout << "\n=== SCOREBOARD ===\n";
    line(m);
    cout << "|  Team  |";
    for (int j = 1; j <= m; j++) cout << setw(4) << ("P" + to_string(j)) << "  |";
    cout << "\n";
    line(m);
    for (int i = 1; i <= n; i++) {
        cout << "|" << setw(5) << i << "   |";
        for (int j = 1; j <= m; j++) {
            string cell = ".";
            if (solved[i][j]) cell = "+" + (wrong[i][j] ? to_string(wrong[i][j]) : "");
            else if (wrong[i][j]) cell = "-" + to_string(wrong[i][j]);
            cout << setw(4) << cell << "  |";
        }
        cout << "\n";
    }
    line(m);
    cout << "+ Accepted   - Wrong Answer   . no tries\n";
    vector<vector<ll>> pre(n + 1, vector<ll>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            pre[i][j] = (solved[i][j] ? wrong[i][j] : 0)
                      + pre[i-1][j] + pre[i][j-1] - pre[i-1][j-1];
    int q;
    cin >> q;
    cout << "\n=== QUERIES ===\n";
    for (int k = 1; k <= q; k++) {
        int c1, p1, c2, p2;
        cin >> c1 >> p1 >> c2 >> p2;
        ll sum = pre[c2][p2] - pre[c2][p1-1] - pre[c1-1][p2] + pre[c1-1][p1-1];
        cout << "[" << k << "] Teams " << c1 << "-" << c2
             << " | Problems " << p1 << "-" << p2
             << " | Wrong before AC: " << sum << "\n";
    }
}

