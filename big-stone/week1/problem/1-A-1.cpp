#include <bits/stdc++.h>
using namespace std;

int data[9],ans, n=9, r=7;

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

void solve(){
    int sum = 0;
    for(int i=0; i<r; i++){
        sum += data[i];
    }

    if(sum == 100){
        sort(data, data + r);
        for(int i=0; i<r; i++)
            cout << data[i] << "\n";
    }
}

void permutation(int n, int r, int here){
    if(here == r){
        solve();
        return;
    }

    for(int i=here; i<n; i++){
        swap(data[i], data[here]);
        permutation(n,r,here+1);
        swap(data[i], data[here]);
    }
}

int main(){
    for(int i=0; i<9; i++)
        cin >> data[i];


    return 0;
}
