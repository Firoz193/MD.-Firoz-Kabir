#include <bits/stdc++.h>
using namespace std;

void findSubStr(string text, string pattern){
    vector<int> position;

    int n = text.size();
    int m = pattern.size();

    for(int i=0; i<n-m+1; i++){
        position.clear();
        for(int j=0; j<m; j++){
            if(text[i+j] == pattern[j]){
                position.push_back(i+j);
            } else {
                break;
            }
        }
        if(pattern.size() == position.size()){
            break;
        }
    }

    if(pattern.size() == position.size()){
        cout << "Pattern is matching at index : " << position[0] << endl;
    } else{
        cout << "Pattern is not found!! " << endl;
    }
    
}

int main(){
    string text, pattern;
    getline(cin, text);
    getline(cin, pattern);

    findSubStr(text, pattern);

    return 0;
}