#ifndef EXPRESSION_EVALUATOR_H
#define EXPRESSION_EVALUATOR_H

#include <string>
#include <stack>
#include <cmath>
#include <cctype>
#include <stdexcept>
#include <sstream>
#include <iostream>
#include <vector>

namespace ExpressionEvaluator {

    //判断运算符优先级
    int getPrecedence(char op) {
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        return 0;
    }
    //判断字符串是否为操作数，支持负数和科学计数法
    bool isNum(const std::string &s) {
        if (s.empty()) 
            return false;
        bool decimalPointFound = false;
        bool exponentFound = false;
        for (size_t i = 0; i < s.length(); i++) {
            char c = s[i];
            if (std::isdigit(c)) {
                continue;
            } else if (c == '.' && !decimalPointFound) {
                decimalPointFound = true; 
            } else if ((c == 'e' || c == 'E') && !exponentFound && i > 0 && std::isdigit(s[i-1])) {
                exponentFound = true;
            } else if ((c == '+' || c == '-') && exponentFound && i > 0 && (s[i-1] == 'e' || s[i-1] == 'E')) {
            } else {
                return false; 
            }
        }
        //小数点前后必须有数字
        if (s.front() == '.' || s.back() == '.' || (decimalPointFound && s.find('.') == 0) || (exponentFound && s.find('e') == 0)) {
            return false;
        }
        return true;
        
    }
    //判断是否为操作符
    bool isOp(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/';
    }
    //判断其中字符是否合法
    bool isValid(char c) {
        return std::isdigit(c) || c == '.' || c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')';
    }
    //判断括号匹配性
    bool isMatched(const std::string &expr) {
        std::stack<char> s;
        for (char c : expr) {
            if (c == '(') {
                s.push(c);
            } else if (c == ')') {
                if (s.empty()) return false;
                s.pop();
            }
        }
        return s.empty();
    }
    //基本运算函数
    double applyOperator(double a, double b, char op) {
        switch (op) {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/': 
                if (b == 0) throw std::invalid_argument("Division by zero");
                return a / b;
            default: throw std::invalid_argument("Invalid operator");
        }
    }
    //表达式求值函数
    double evaluateExpression(const std::string &expr) {
        if (!isMatched(expr)) {
            throw std::invalid_argument("Mismatched parentheses");
        }

        std::stack<double> values;
        std::stack<char> ops;
        std::string number = "";
        bool lastWasOp = true;  //用来跟踪前一个字符是否是运算符
        bool isNegative = false; //用于判断是否是负数
        bool isScientific = false; //用于处理科学计数法

        for (size_t i = 0; i < expr.length(); i++) {
            char c = expr[i];

            if (std::isspace(c)) continue; 

            //处理数字和科学计数法
            if (std::isdigit(c) || c == '.' || (c == 'e' || c == 'E') || (c == '-' && (i == 0 || isOp(expr[i - 1]) || expr[i - 1] == '(' || expr[i - 1] == 'e' || expr[i - 1] == 'E'))) {
            if (c == '-' && (i == 0 || isOp(expr[i - 1]) || expr[i - 1] == '(')) {
                isNegative = true;
                continue;
            }
            if (c == 'e' || c == 'E') {
                isScientific = true;
            }
            number += c;
            lastWasOp = false;
        } else {
            //对整合的字符串进行处理
            if (!number.empty()) {
                if (!isNum(number)) {
                    throw std::invalid_argument("Illegal number format");
                }
                double value = std::stod(number);
                if (isNegative) {
                    value = -value; //负数处理
                }
                values.push(value);
                number = "";
                isNegative = false; 
                isScientific = false;
            }
                if (c == '(') {
                    ops.push(c);
                    lastWasOp = true;
                }
                else if (c == ')') {
                    while (!ops.empty() && ops.top() != '(') {
                        double b = values.top(); values.pop();
                        double a = values.top(); values.pop();
                        char op = ops.top(); ops.pop();
                        values.push(applyOperator(a, b, op));
                    }
                    ops.pop(); 
                    lastWasOp = false;
                }
                else if (isOp(c)) {
                    if (lastWasOp) {
                        throw std::invalid_argument("ILLEGAL");
                    }
                    while (!ops.empty() && getPrecedence(ops.top()) >= getPrecedence(c)) {
                        double b = values.top(); values.pop();
                        double a = values.top(); values.pop();
                        char op = ops.top(); ops.pop();
                        values.push(applyOperator(a, b, op));
                    }
                    ops.push(c);
                    lastWasOp = true;
                } else {
                    throw std::invalid_argument("Invalid character in expression");
                }
            }
        }

        if (!number.empty()) {
            if (!isNum(number)) {
                throw std::invalid_argument("ILLEGAL");
            }
            double value = std::stod(number);
                if (isNegative) {
                    value = -value; //负数处理
                }
                values.push(value);
        }

        while (!ops.empty()) {
            double b = values.top(); values.pop();
            double a = values.top(); values.pop();
            char op = ops.top(); ops.pop();
            values.push(applyOperator(a, b, op));
        }

        return values.top();
    }
}

#endif
