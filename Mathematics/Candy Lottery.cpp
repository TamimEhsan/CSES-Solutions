#include "bits/stdc++.h"
using namespace std;


long double roundHalfToEven(long double x, int precision) {
    long double scale = powl(10.0L, precision);
    x *= scale;

    long double base = floorl(x);
    long double frac = x - base;
    const long double eps = 1e-9L;

    if (fabsl(frac - 0.5L) < eps) {
        if (fmodl(base, 2.0L) != 0)
            base++;
    } else if (frac > 0.5L) {
        base++;
    }

    return base / scale;
}

int main(){
    int n,k;
    cin>>n>>k;
    long double res = 0;
    for(int i=1;i<=k;i++){
        long double a = 1.0, b = 1.0;
        for(int j=0;j<n;j++) a *= (long double)i/k, b *= (long double)(i-1)/k;
        res+=(a-b)*i;
    }
    cout<<fixed<<setprecision(6);
    cout<<roundHalfToEven(res,6);
}