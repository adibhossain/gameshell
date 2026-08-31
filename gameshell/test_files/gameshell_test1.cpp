#include<bits/stdc++.h>
#include<windows.h>
#include<conio.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>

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
using namespace __gnu_pbds;

#define endl "\n"
#define TC ll tc; cin >> tc; for(ll cc=1;cc<=tc;cc++)
#define ordered_set tree<ll,null_type,greater<ll>,rb_tree_tag,tree_order_statistics_node_update>
typedef long long ll;
typedef double ld;

class BlankScreen
{
    protected:
        int width,height;
        char bound_char;
        vector<vector<char>> grid;
    public:
        BlankScreen() {
            setBound_Char('#');
            setGrid();
        }
        void setBound_Char(char ch) {
            bound_char = ch;
        }
        void setWidth() {
            CONSOLE_SCREEN_BUFFER_INFO csbi;
            GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
            width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        }
        int getWidth() { return width; }
        void setHeight() {
            CONSOLE_SCREEN_BUFFER_INFO csbi;
            GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
            height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1 - 1; /// -4 here for testing, -1 for getch() cursor
        }
        int getHeight() { return height; }
        void setBoundary() {
            for(int i=0;i<height;i++) grid[i][0]=grid[i][width-1]=bound_char;
            for(int i=0;i<width;i++) grid[0][i]=grid[height-1][i]=bound_char;
        }
        void setGrid() {
            setWidth();
            setHeight();
            grid.clear();
            grid.resize(height,vector<char>(width,' '));
            setBoundary();
        }
        void printGrid() {
            system("cls");
            for(int i=0;i<height;i++)
            {
                for(int j=0;j<width;j++) cout << grid[i][j];
                cout << endl;
            }
        }
};

class Content
{
    protected:
        int vertical_alignment;
        int horizontal_alignment;
        vector<string> content;
        int max_content_line;
    public:
        static constexpr int TOP = 0;
        static constexpr int LEFT = 0;
        static constexpr int CENTER = 1;
        static constexpr int RIGHT = 2;
        static constexpr int BOTTOM = 2;
        Content(vector<string> content, int VALIGN, int HALIGN) {
            setAlignment(VALIGN,HALIGN);
            setContent(content);
            setMaxContentLine(content);
        }
        void setAlignment(int v,int h) {
            if(v==TOP || v==CENTER || v==BOTTOM) vertical_alignment = v;
            if(h==LEFT || h==CENTER || h==RIGHT) horizontal_alignment = h;
        }
        void setContent(vector<string> content) {
            this->content.clear();
            for(auto s:content) this->content.push_back(s);
        }
        void addContent(vector<string> content) {
            for(auto s:content) this->content.push_back(s);
        }
        vector<string> getContent() {
            return content;
        }
        void setMaxContentLine(vector<string> &content) {
            max_content_line = 0;
            for(auto &s:content) max_content_line = max(max_content_line,(int)s.size());
        }
        void hpadContent(vector<string> &content) {
            switch(horizontal_alignment)
            {
                case LEFT:
                    for(auto &s:content) while(s.size()<max_content_line) s.push_back(' ');
                    break;
                case CENTER:
                    for(auto &s:content) {
                        string temp((max_content_line - s.size()) / 2,' ');
                        s.insert(0,temp);
                        while(s.size()<max_content_line) s.push_back(' ');
                    }
                    break;
                case RIGHT:
                    for(auto &s:content) {
                        string temp(max_content_line-s.size(),' ');
                        s.insert(0,temp);
                    }
                    break;
                default:;
            }
        }
        void hpadContent() { hpadContent(this->content); }
};

class SingleContentScreen : public Content, public BlankScreen
{
    protected:
        int id;
        string title;
        vector<string> tcontent;
        int tx;
        int vx;
        int hx;
        bool showtitle;
        bool titledecor;
        bool vgap;
        bool hgap;
        pair<int,int> nextPage;
    public:
        SingleContentScreen(int id,string title,int vx,int hx,bool showtitle,bool titledecor,bool vgap,bool hgap,pair<int,int> nextPage,vector<string> content,int VALIGN,int HALIGN) : Content(content,VALIGN,HALIGN), BlankScreen() {
            this->id = id;
            this->title = title;
            setAttributes(vx,hx,showtitle,titledecor,vgap,hgap);
            this->nextPage = nextPage;
            truncateContent();
            hpadContent(tcontent);
            gridContent();
        }
        pair<int,int> getNextPage() { return nextPage; }
        void setAttributes(int vx,int hx,bool showtitle,bool titledecor,bool vgap,bool hgap) {
            this->tx = 3 + (titledecor?2:0);
            this->vx = vx + 2 + (showtitle?tx:0);
            this->hx = hx + 2;
            this->showtitle = showtitle;
            this->titledecor = titledecor;
            this->vgap = vgap;
            this->hgap = hgap;
        }
        void truncateContent() {
            tcontent.clear();
            int cnt=0;
            for(auto s:content)
            {
                cnt++;
                string t="";
                int cntcnt=0;
                for(auto ch:s)
                {
                    cntcnt++;
                    t.push_back(ch);
                    if(hgap && cntcnt<s.size()) t.push_back(' ');
                }
                s=t;
                if(tcontent.size()==height-vx) break;
                if(s.size()>width-hx) s.resize(width-hx);
                tcontent.push_back(s);
                if(tcontent.size()==height-vx) break;
                if(vgap && cnt<content.size()) tcontent.push_back("");
            }
            setMaxContentLine(tcontent);
        }
        tuple<int,int,int> getPQR() {
            int p=0,q=0,r=0;
            switch(vertical_alignment)
            {
                case TOP:
                    p = 1 + (showtitle?tx:0);
                    break;
                case CENTER:
                    p = (height - vx - tcontent.size()) / 2 + 1 + (showtitle?tx:0);
                    break;
                case BOTTOM:
                    p = height - tcontent.size() - 1;
                    break;
                default:;
            }
            switch(horizontal_alignment)
            {
                case LEFT:
                    q = 1;
                    r = 1;
                    break;
                case CENTER:
                    q = (width - hx - max_content_line) / 2 + 1;
                    r = (width - hx - title.size() - (titledecor?2:0)) / 2 + 1;
                    break;
                case RIGHT:
                    q = width - max_content_line - 1;
                    r = width - title.size() - (titledecor?2:0) - 1;
                    break;
                default:;
            }
            return tuple<int,int,int>({p,q,r});
        }
        void gridContent() {
            tuple<int,int,int> pqr = getPQR();
            int p=get<0>(pqr),q=get<1>(pqr),r=get<2>(pqr);
            if(showtitle)
            {
                int tp=(tx-1)/2+1;
                for(int i=0;i<title.size();i++) grid[tp][r+titledecor+i]=title[i];
                if(titledecor)
                {
                    grid[tp-1][r]='/'; for(int i=0;i<title.size();i++) grid[tp-1][r+1+i]='-'; grid[tp-1][r+1+title.size()]='\\';
                    grid[tp][r]='|'; grid[tp][r+1+title.size()]='|';
                    grid[tp+1][r]='\\'; for(int i=0;i<title.size();i++) grid[tp+1][r+1+i]='-'; grid[tp+1][r+1+title.size()]='/';
                }
            }
            for(int i=0;i<tcontent.size();i++) for(int j=0;j<max_content_line;j++) grid[p+i][q+j]=tcontent[i][j];
        }
        void refresh(bool reload=false) {
            int temp_w = width, temp_h = height;
            setWidth(); setHeight();
            bool resChanged = (temp_w!=width || temp_h!=height);
            if(resChanged || reload) {
                setGrid();
                truncateContent();
                hpadContent(tcontent);
                gridContent();
            }
        }
        bool operator++(int) {
            return true;
        }
        bool operator--(int) {
            return true;
        }
};

class Menu : public SingleContentScreen
{
    protected:
        int select;
        vector<pair<int,int>> nextMenus;
    public:
        Menu(int select,vector<pair<int,int>> nextMenus,int id,string title,int vx,int hx,bool showtitle,bool titledecor,bool vgap,bool hgap,vector<string> content,int VALIGN,int HALIGN) : SingleContentScreen(id,title,vx,hx,showtitle,titledecor,vgap,hgap,{-1,-1},content,VALIGN,HALIGN) {
            this->select = select;
            setMenus(nextMenus);
            for(auto &s:this->content) transform(s.begin(),s.end(),s.begin(),::tolower);
            refresh(true);
        }
        void setMenus(vector<pair<int,int>> nextMenus) {
            this->nextMenus.clear();
            for(auto x:nextMenus) this->nextMenus.push_back(x);
        }
        tuple<int,int,int> getTCix(int idx) {
            tuple<int,int,int> pqr = getPQR();
            int p=get<0>(pqr)+idx*(vgap?2:1),q1=get<1>(pqr);
            int q2=q1+max_content_line-1,t1=-1,t2=-1;
            for(int i=q1;i<q2 && t1==-1;i++) if(grid[p][i]!=' ' && grid[p][i]!='*') t1=i;
            for(int i=q2;i>q1 && t2==-1;i--) if(grid[p][i]!=' ' && grid[p][i]!='*') t2=i;
            if(t1==-1) t1=q1;
            if(t2==-1) t2=q2;
            return {p,t1,t2};
        }
        bool isAlphabet(char ch) {
            if(ch>='a' && ch<='z') return true;
            if(ch>='A' && ch<='Z') return true;
            return false;
        }
        void gridCase(int p,int t1,int t2,int ch) {
            for(int i=t1;i<=t2;i++) if(isAlphabet(grid[p][i]) && isAlphabet(grid[p][i]+ch)) grid[p][i]+=ch;
        }
        void setSelect(int ch=-32,char g='*') {
            tuple<int,int,int> pt1t2 = getTCix(select);
            int p=get<0>(pt1t2),t1=get<1>(pt1t2),t2=get<2>(pt1t2);
            gridCase(p,t1,t2,ch);
            grid[p][t1-1]=grid[p][t2+1]=g;
            if(g=='*') nextPage=nextMenus[select];
        }
        int getSelect() { return select; }
        bool operator++(int) {
            setSelect(32,' ');
            select++;
            select%=content.size();
            setSelect();
            return false;
        }
        bool operator--(int) {
            setSelect(32,' ');
            select--;
            select+=content.size();
            select%=content.size();
            setSelect();
            return false;
        }
        void refresh(bool reload=false) {
            int temp_w = width, temp_h = height;
            setWidth(); setHeight();
            bool resChanged = (temp_w!=width || temp_h!=height);
            if(resChanged || reload) {
                setGrid();
                truncateContent();
                hpadContent(tcontent);
                gridContent();
                setSelect();
            }
        }
};

template <typename T>
bool run(T &page,stack<pair<int,int>> &st) {
    page.printGrid();
    while(1) {
        int ch; ch = _getch();
        if(ch==27) return true;
        if(ch==8 || ch==13) {
            if(ch==8) st.pop();
            else st.push(page.getNextPage());
            break;
        }
        if (ch != 0 && ch != 224) continue;
        else
        {
            ch = _getch();
            bool cont=false;
            switch(ch)
            {
                case 72: /// UP
                    cont=page--;
                    break;
                case 80: /// DOWN
                    cont=page++;
                    break;
                default:
                    cont=true;
            }
            if(cont) continue;
            page.refresh();
            page.printGrid();
        }
    }
    return false;
}



int main()
{
    FLASH //read //write
    srand(time(0));
    HWND window;
    AllocConsole();
    window = FindWindowA("ConsoleWindowClass", NULL);
    ShowWindow(window, SW_MAXIMIZE);

    /// code here
    //welcome();
//    Content c1({"THIS IS DEFAULT TEXT","THIS IS ALSO DEFAULT TEXT","THIS IS DEFAULT TEXT IN THIRD AND FINAL LINE"},Content::CENTER,Content::CENTER);
//    Content c2({"ADIB","HOSSAIN","BILTU"},Content::CENTER,Content::RIGHT);
//    c1.hpadContent(); c2.hpadContent();
//    for(int i=0;i<3;i++) cout << c1.getContent()[i] << "    " << c2.getContent()[i] << endl;

//    Menu s1(0,
//            {{-1,-1},{-1,-1},{-1,-1}},
//            1,
//           "Home",
//           0,0,true,true,true,true,
//           {"THIS IS DEFAULT TEXT","THIS IS ALSO DEFAULT TEXT","THIS IS DEFAULT TEXT IN THIRD AND FINAL LINE"},
//           Content::CENTER,
//           Content::CENTER);

    SingleContentScreen splash[]={
        SingleContentScreen(
                            0,
                            "W E L C O M E",
                            0,0,true,true,true,true,
                            {1,0},
                            {"THIS IS DEFAULT TEXT off this splash screen","THIS IS ALSO DEFAULT TEXT","THIS IS DEFAULT TEXT IN THIRD AND FINAL LINE"},
                            Content::CENTER,
                            Content::CENTER
        )
    };
    Menu menus[]={
        Menu(
            0,
            {{-1,-1},{-1,-1},{-1,-1}},
            0,
            "Home",
            0,0,true,true,true,true,
            {"THIS IS DEFAULT TEXT","THIS IS ALSO DEFAULT TEXT","THIS IS DEFAULT TEXT IN THIRD AND FINAL LINE"},
            Content::CENTER,
            Content::CENTER
        )
    };
    stack<pair<int,int>> st;
    st.push({0,0});
    while(!st.empty())
    {
        bool exit=false;
        pair<int,int> pr=st.top();
        if(pr.first==0) {
            exit=run<SingleContentScreen>(splash[pr.second],st);
        }
        else if(pr.first==1) {
            exit=run<Menu>(menus[pr.second],st);
        }
        else if(pr.first==2) break; /// for algorithm page later
        else st.pop();
        if(exit) while(!st.empty()) st.pop();
    }


//    s1.printGrid();
//    int ch;
//    while ((ch = _getch()) != 27)
//    {
//        if (ch != 0 && ch != 224) continue;
//        else
//        {
//            ch = _getch();
//            switch(ch)
//            {
//                case 72: /// UP
//                    s1--;
//                    break;
//                case 80: /// DOWN
//                    s1++;
//                    break;
//                default:
//                    continue;
//            }
//            s1.refresh();
//            s1.printGrid();
//        }
//    }


//    s1.printGrid();
//    getch();
//    s1.refresh();
//    s1.printGrid();
//    getch();
//    getchar();
//    BlankScreen sc;
//    sc.printGrid();
//
//    char a; cin >> a;
//    system("cls");
//    sc.setBound_Char(a);
//    sc.setGrid();
//    sc.printGrid();

    //ShowWindow(window, SW_RESTORE);
    return 0;
}
