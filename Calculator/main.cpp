#include <iostream>
#include <string>
#include "expression_evaluator.h"

void runTests() {
    std::vector<std::string> testExpressions = {
        "(1+2)*(3+4)",              //包含多个括号
        "3+2*(7-3)/4",              //更复杂的混合运算
        "2+5*3+2",
        "2+5*(3+2)",                //检验乘法和加法的优先级
        "3.14*2",                   //包含小数的乘法
        "3.14*(2+1)",               //小数和括号
        "15.7/5",                   //小数的除法
        "(3*(7.5-4.5)+1)/2",        //多重括号
        "1+-2.1",
        "-5*2/(2+3)",               
        "-1-5/-2",                  //含负号运算
        "-1+2e2*(10/2)",
        "2e3*-2--3",                
        "2e-2+2",                   //含科学计数法运算
        "1/0",                      //除零错误
        "3+2*@",                    //无效字符
        "3+5*(3+2",                 //括号不匹配
        "3.14.15-3.5",
        "2.*3",                     //小数点错误
        "4++7",                     //运算符连续使用
        "2+(/2)",
        "2ee",
        "-3e4e2",                   //其他非法输入
    };

    std::cout << "\n开始运行测试...\n";

    for (const auto &expr : testExpressions) {
        try {
            double result = ExpressionEvaluator::evaluateExpression(expr);
            std::cout << "表达式: " << expr << " 结果: " << result << std::endl;
        } catch (const std::invalid_argument &e) {
            std::cout << "表达式: " << expr << " 结果: ILLEGAL" << std::endl;
        }
    }
}

int main() {
    runTests();         //运行测试

    std::string expression;
    std::cout << "\n请输入一个表达式: ";
    std::getline(std::cin, expression);        //接收用户输入

    try {
        double result = ExpressionEvaluator::evaluateExpression(expression);
        std::cout << "结果: " << result << std::endl;
    } catch (const std::invalid_argument &e) {
        std::cout << "ILLEGAL" << std::endl;
    }

    return 0;
}
