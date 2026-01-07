#include<bits/stdc++.h>
 
using namespace std;

string sttostr(stack <char> s){
    string str;
    while(!s.empty()){
        str = str + s.top();
        s.pop();
    }
    reverse(str.begin(),str.end());
    return str;
}

bool isop(char c){
    if(c=='+'||c=='-'||c=='*'||c=='/'||c=='^') {
        return true;
    }
    else return false;
}

int pre(char c){
    if(c=='^')
    return 3;
    else if(c=='*'||c=='/')
    return 2;
    else if(c=='+'||c=='-')
    return 1;
    else
    return -1;
}

string itop(string infix){
    stack <char> s;
    string postfix;

    cout<<left<<setw(10)<<"SYMBOL"<<setw(15)<<"STACK"<<"POSTFIX"<<endl;
    cout << "-------------------------------------------------" << endl;

    for (int i = 0; i < infix.length(); i++){
        if ((infix[i]>='a'&&infix[i]<='z')||(infix[i]>='A'&&infix[i]<='Z')){
            postfix+=infix[i];
        }
        else if(infix[i]=='(') {
            s.push(infix[i]);
        }
        else if(infix[i]==')') {
            while(s.top()!='(') {
                postfix+=s.top();
                s.pop();
            }
            if(s.top()=='('){
                s.pop();
            }
        }
        else if(isop(infix[i])) {
            while(!s.empty() && pre(s.top())>=pre(infix[i])) {
                postfix+=s.top();
                s.pop();
            }
            s.push(infix[i]);
        }
        cout<<left<<setw(10)<<infix[i]<<setw(15)<<sttostr(s)<<postfix<<endl;
    }

    while(!s.empty()){
        postfix+=s.top();
        s.pop();

        cout<<left<<setw(10)<<" "<<setw(15)<<sttostr(s)<<postfix<<endl;
    }
    return postfix;
}

int main() {
    string infix_exp, postfix_exp;
    cout<<"Enter the infix expression: "<<endl;
    cin>>infix_exp;

    cout << "INFIX -> POSTFIX Conversion process:" << endl;

    postfix_exp= itop(infix_exp);
    cout<<"INFIX EXPRESSION : "<<infix_exp<<endl;
    cout<<"POSTFIX EXPRESSION : "<<postfix_exp<<endl;

    return 0;
}