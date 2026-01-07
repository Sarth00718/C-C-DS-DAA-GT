#include <iostream>
#include <stack>
using namespace std;

bool isop(char c) {
    if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
        return true;
    }
    return false;
}

int pre(char c) {
    if (c == '^') {
        return 3;
    } else if (c == '*' || c == '/') {
        return 2;
    } else if (c == '+' || c == '-') {
        return 1;
    }
    return -1;
}

string itop(string infix) {
    stack<char> s;
    string postfix;
    
    for (int i = 0; i < infix.length(); i++) {
        if ((infix[i] >= 'a' && infix[i] <= 'z') || (infix[i] >= 'A' && infix[i] <= 'Z')) {
            postfix += infix[i];
        }
        else if (isop(infix[i])) {
            while (!s.empty() && pre(infix[i]) <= pre(s.top())) {
                postfix += s.top();
                s.pop();
            }
            s.push(infix[i]);
        }
    }
    
    while (!s.empty()) {
        postfix += s.top();
        s.pop();
    }
    
    return postfix;
}

int main() {
    string infix_exp, postfix_exp;
    cout << "Enter the infix expression: " << endl;
    cin >> infix_exp;

    cout << "INFIX EXPRESSION: " << infix_exp << endl;
    postfix_exp = itop(infix_exp);
    cout << "POSTFIX EXPRESSION: " << postfix_exp << endl;

    return 0;
}
