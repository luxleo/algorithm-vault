//26.12.28
#include <bits/stdc++.h>
using namespace std;

string s;

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

bool is_vowel(char c){
    if(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') return true;
    return false;
}

int main(){
    fastIO();

    while(cin >> s && s != "end"){
        int lcnt = 0, vcnt = 0, vnum = 0;
        bool flag = false;
        char prev = '!';
        for(int i=0; i< s.size(); i++){
            char cur = s[i];
            if(is_vowel(cur)){
                vnum++;
                vcnt++;
                lcnt = 0;
            } else {
                vcnt = 0;
                lcnt++;
            }

            if(vcnt == 3 || lcnt == 3){
                flag = true;
                break;
            }

            if (prev == cur && cur != 'e' && cur != 'o') { // 수정 2
                flag = true;
                break;
            }

            prev = cur;
        }
        if(vnum == 0) flag=true;
        if(flag) cout << "<" << s << ">" << " is not acceptable.\n";
        else cout << "<" << s << ">" << " is acceptable.\n";
    }
    return 0;
}
