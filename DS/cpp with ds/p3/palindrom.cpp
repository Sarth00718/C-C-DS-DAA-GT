#include <iostream>
#include <stack>
using namespace std;

bool ispal(int n){
    stack<int> s;
    int ori=n;
    while(n>0){
        s.push(n%10);
        n/= 10;
    }
    int rev=0;
    int pro=1;
    while (!s.empty())
    {
        rev+=s.top()*pro;
        s.pop();
        pro*=10;
    }
    return ori==rev;
}
int main() {
    int n;
    cin>>n;
    if(ispal(n)){
        cout<<"YES"<<endl;
    }
    else{
        cout<<"NO"<<endl;
    }
    return 0;
}