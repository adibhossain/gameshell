#include <bits/stdc++.h>

using namespace std;

void __print(int x) {cerr << x;}
void __print(long x) {cerr << x;}
void __print(long long x) {cerr << x;}
void __print(unsigned x) {cerr << x;}
void __print(unsigned long x) {cerr << x;}
void __print(unsigned long long x) {cerr << x;}
void __print(float x) {cerr << x;}
void __print(double x) {cerr << x;}
void __print(long double x) {cerr << x;}
void __print(char x) {cerr << '\'' << x << '\'';}
void __print(const char *x) {cerr << '\"' << x << '\"';}
void __print(const string &x) {cerr << '\"' << x << '\"';}
void __print(bool x) {cerr << (x ? "true" : "false");}

template<typename T, typename V>
void __print(const pair<T, V> &x) {cerr << '{'; __print(x.first); cerr << ','; __print(x.second); cerr << '}';}
template<typename T>
void __print(const T &x) {int f = 0; cerr << '{'; for (auto &i: x) cerr << (f++ ? "," : ""), __print(i); cerr << "}";}
void _print() {cerr << "]\n";}
template <typename T, typename... V>
void _print(T t, V... v) {__print(t); if (sizeof...(v)) cerr << ", "; _print(v...);}

typedef long long ll;
#define debug_arr(a,n) Debug_Arr(a,n,#a)
template<class T>
void Debug_Arr(T *a,ll n,string s)
{
    vector<T> v;
    for(ll i=0;i<n;i++) v.push_back(a[i]);
    cerr << "[" << s << "] = ["; _print(v);
}

#ifndef ONLINE_JUDGE
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
#else
#define debug(x...)
#endif

/**
include this bellow header file
#ifndef ONLINE_JUDGE
#include"debugger.h"
#define FLASH
#define read freopen("input.txt", "r", stdin);
#define write freopen("output.txt", "w", stdout);
#else
#define debug(x...)
#define debug_arr(a,n)
#define FLASH ios_base::sync_with_stdio(false); cin.tie(NULL);
#define read
#define write
#endif
**/
