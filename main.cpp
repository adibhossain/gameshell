#include<bits/stdc++.h>
#include<windows.h>
#include<conio.h>
#include"gameshell/gameshell.h"

#if 1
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

using namespace std;

#define endl "\n"
#define TC ll tc; cin >> tc; for(ll cc=1;cc<=tc;cc++)
typedef long long ll;
typedef double ld;

int main()
{
    FLASH //read //write
    srand(time(0));
    HWND window;
    AllocConsole();
    window = FindWindowA("ConsoleWindowClass", NULL);
    ShowWindow(window, SW_MAXIMIZE);

//    ofstream errFile("error.txt");
//    streambuf* oldCerr = cerr.rdbuf();
//    cerr.rdbuf(errFile.rdbuf());
//    cerr << "This goes to error.txt\n";

    gameshell_driver(dummy_peripheral_function);

//    cerr.rdbuf(oldCerr);

    //ShowWindow(window, SW_RESTORE);
    return 0;
}
