#include <bits/stdc++.h>
using namespace std;

vector<int> prefixArray(string s){
    vector<int> pa(s.size(), 0);
    int i=1, j=0;

    while(i<s.size()){
        if(s[i] == s[j]){
            pa[i] = j+1;
            i++, j++;
        } else if(j == 0){
            pa[i] = 0;
            i++;
        } else {
            j = pa[j-1];
        }
    }
    return pa;
}

void KMP(string& text, string& pattern){
    int n = text.size();
    int m = pattern.size();
    int i = 0, j = 0;

    if(m>n || m == 0){
        cout << "No match found!! " << endl;
        return;
    }

    vector<int> pa = prefixArray(pattern);
    while (i<n){
        if(text[i] == pattern[j]){
            i++, j++;
            if(j == m){
                cout << "Substring found at index : " << i-m << endl;
                return;
            }
        } else if(j>0){
            j = pa[j-1];
        } else {
            i++;
        }
    }

    cout << pattern << " is not fouond of " << text << endl;
    return;
}

int main(){
    string text, pattern;
    getline(cin, text);
    getline(cin, pattern);

    KMP(text, pattern);

    return 0;
}