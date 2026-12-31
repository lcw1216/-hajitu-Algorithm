#include <bits/stdc++.h>
using namespace std;
using ll = long long;
//给出三个点的坐标，更新
int main() {
    array<array<ll, 3>, 4> p;
    for (auto &point : p) for (auto &x : point) cin >> x;
    for (int i = 1; i < 4; ++i)
        for (int j = 0; j < 3; ++j) p[i][j] -= p[0][j];
    auto u = p[1], v = p[2], w = p[3];
    ll det = u[0] * (v[1] * w[2] - v[2] * w[1])
            - u[1] * (v[0] * w[2] - v[2] * w[0])
            + u[2] * (v[0] * w[1] - v[1] * w[0]);
    cout << fixed << setprecision(12) << abs(det) / 6.0 << '\n';
}