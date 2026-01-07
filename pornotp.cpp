

#include <bits/stdc++.h>
#define NSD ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);

using namespace std;

#define ll long long
#define pb push_back
#define vll vector<ll>
#define srt(v) sort(v.begin(), v.end());
#define fori(start,n) for (ll i = start; i < n; i++)
#define forj(start,n) for (ll j = start; j < n; j++)
#define fork(start,n) for (ll k = start; k < n; k++)
#define forl(start,n,step) for (ll l = start; l < n; l += step)
#define form(start,n,step) for (ll m = start; m < n; m += step)
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define mp make_pair
#define fi first
#define se second
#define cy cout << "YES" << endl
#define cn cout << "NO" << endl
const int MOD = 1e9 + 7;
const double PI = 3.14159265358979323846;

int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
int lcm(int a, int b) { return (a / gcd(a, b)) * b; }

int main() {
    NSD
    int t;
    cin >> t;
    while (t--) {
        int a,b,c,d,x,sum;
        cin>>a>>b>>c>>d;
        fori(0,a){
            cin>>x;
        }
        forj(0,b){
            cin>>x;
        }
        cout<<a+b<<endl;
    }
    return 0;
}