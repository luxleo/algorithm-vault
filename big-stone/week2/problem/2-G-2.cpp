#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1001;
int N,C,a[MAXN];
map<int,int> freq, loc; // freq : 숫자 나온 횟수 , loc : 숫자 나온 최초 위치

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

bool cmp(pair<int,int> a, pair<int,int> b){
    if(a.first == b.first) return loc[a.second] < loc[b.second]; // 빈도수 같으면 먼저 위치 나온 녀석으로 최소 정렬
    return a.first > b.first; // 빈도 수 큰게 앞에 오도록 (역 정렬)
}

int main(){
    fastIO();
    cin >> N >> C;
    for(int i=0; i<N; i++){
        cin >> a[i];
        freq[a[i]]++;
        // 최초 나온 위치 기록
        if(freq[a[i]] == 1) loc[a[i]] = i;
    }
    vector<pair<int,int>> v;

    // (빈도수, 해당 숫자) 를 원소로 갖는 벡터 생성
    for(auto it : freq)
        v.emplace_back(it.second, it.first);

    sort(v.begin(), v.end(), cmp);
    for(auto it : v)
        for(int i = 0; i<it.first; i++)
            cout << it.second << ' ';
    cout << '\n';
    return 0;
}
