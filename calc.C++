#include <iostream>
#include <stack>
#include <cmath>
#include <string>
using namespace std;

class Calculator {
public:

    int prio(char op) {
        if (op == '+' || op == '-')
        return 1;
        if (op == '*' || op == '/') 
        return 2;
        if (op == '^') return 3;
        return 0;
    }

    double calc(double a, double b, char op) {
        switch (op) {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/': return (b != 0) ? a / b : 0;
            case '^': return pow(a, b);
        }
        return 0;
    }

    double evaluate(string expr) {
        stack<double> values;
        stack<char> ops;

        for (int i = 0; i < expr.length(); i++) {

            if (expr[i] == ' ') continue;

           if (isdigit(expr[i]) || expr[i] == '.') {
    string num = "";
    while (i < expr.length() && (isdigit(expr[i]) || expr[i] == '.')) {
        num += expr[i];
        i++;
    }
    i--;
    values.push(stod(num));  
}

            else if (expr[i] == '(') {
                ops.push(expr[i]);
            }

            else if (expr[i] == ')') {
                while (!ops.empty() && ops.top() != '(') {
                    double b = values.top();
                    values.pop();
                    double a = values.top();
                    values.pop();
                    char op = ops.top();
                    ops.pop();
                    values.push(calc(a, b, op));
                }
                ops.pop();
            }

            else {
                while (!ops.empty() && prio(ops.top()) >= prio(expr[i])) {
                    double b = values.top(); values.pop();
                    double a = values.top(); values.pop();
                    char op = ops.top(); ops.pop();
                    values.push(calc(a, b, op));
                }
                ops.push(expr[i]);
            }
        }

        while (!ops.empty()) {
            double b = values.top(); values.pop();
            double a = values.top(); values.pop();
            char op = ops.top(); ops.pop();
            values.push(calc(a, b, op));
        }

        return values.top();
    }
};

int main() {
    Calculator c;
    string expression;

    cout << "Enter expression: ";
    getline(cin, expression);

    cout << "Result = " << c.evaluate(expression) << endl;

    return 0;
}
