#include <bits/stdc++.h>
using namespace std;

#define int long long int
#define endl "\n"
#define mod 1000000007
#define pb push_back
#define fastio                        \
    ios_base::sync_with_stdio(false); \
    cin.tie(NULL)

bool ok(int t, int n, int k, int h, int s, vector<int> &best)
{
    int b;
    if (t <= n)
        b = t;
    else
    {
        int rem = t - n;
        int cyc = rem / (n + k);
        b = n + cyc * n;
        int r2 = rem % (n + k);
        if (r2 > k)
            b += min<int>(n, r2 - k);
    }
    int q = b / n, r = b % n;
    int dmg = q * s;
    if (r)
        dmg += best[r];
    return dmg >= h;
}

void solve()
{
    int n, h, k;
    cin >> n >> h >> k;

    vector<int> a(n + 1);
    int s = 0;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        s += a[i];
    }

    vector<int> p(n + 1, 0), mn(n + 1, 4e18), mx(n + 2, 0), best(n + 1, 0);

    for (int i = 1; i <= n; i++)
    {
        p[i] = p[i - 1] + a[i];
        mn[i] = min(mn[i - 1], a[i]);
    }

    for (int i = n; i >= 1; i--)
        mx[i] = max(mx[i + 1], a[i]);

    for (int i = 1; i <= n - 1; i++)
    {
        int add = mx[i + 1] - mn[i];
        if (add < 0)
            add = 0;
        best[i] = p[i] + add;
    }

    int lo = -1, hi = ((h + s - 1) / s) * (n + k) + n;

    while (hi - lo > 1)
    {
        int mid = (lo + hi) / 2;
        if (ok(mid, n, k, h, s, best))
            hi = mid;
        else
            lo = mid;
    }

    cout << hi << endl;
}

int32_t main()
{
    fastio;
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}