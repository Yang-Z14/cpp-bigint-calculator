#include "ExpressionEvaluator.h"
#include <cctype>
#include <iostream>
#include "ExceptionHandler.h"
using namespace std;

//获取优先级
int ExpressionEvaluator::getPriority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0; //对于'(' 优先级最低，用于阻止弹栈
}

//执行一次计算
void ExpressionEvaluator::applyOp() {
    if (numStack.size() < 2 || opStack.empty()) {
        throw InvalidExpressionException("操作数不足");
    }
    //栈是后进先出，所以先弹出的是右操作数，后弹出的是左操作数
    BigInteger right = numStack.top(); numStack.pop();
    BigInteger left = numStack.top(); numStack.pop();
    char op = opStack.top(); opStack.pop();
    BigInteger result;
    if (op == '+') result = left + right;
    else if (op == '-') result = left - right;
    else if (op == '*') result = left * right;
    else if (op == '/') result = left / right; //内部会处理除零异常抛出
    numStack.push(result); //算完压回去
}

//核心求值函数
BigInteger ExpressionEvaluator::evaluate(const string& expression) {
    //清空栈（防止上一次计算的数据残留）
    while (!numStack.empty()) numStack.pop();
    while (!opStack.empty()) opStack.pop();
    int n = static_cast<int>(expression.length());
    bool expectOperand = true; //标记当前是否期待输入一个数字
    for (int i = 0; i < n; i++) {
        char c = expression[i];
        //跳过空格
        if (isspace(c)) continue;
        //如果是数字，截取完整数字
        if (isdigit(c)) {
            string numStr = "";
            while (i < n && isdigit(expression[i])) {
                numStr += expression[i];
                i++;
            }
            i--; //回退一格，因为外层for循环还会i++
            //如果前面是负号，需要把负号拼上去
            if (!expectOperand) {
                throw InvalidExpressionException("数字之间缺少运算符");
            }
            //如果栈顶符号是负号
            BigInteger num(numStr);
            while (!opStack.empty() && opStack.top() == '!') {
                num = num * BigInteger(-1); // 每遇到一个负号乘一次 -1
                opStack.pop();
            }
            numStack.push(num);
            expectOperand = false; //读完数字，接下来期待运算符
        }
        //处理左括号
        else if (c == '(') {
            opStack.push('(');
            expectOperand = true;
        }
        //处理右括号
        else if (c == ')') {
            while (!opStack.empty() && opStack.top() != '(') {
                applyOp();
            }
            if (opStack.empty()) throw InvalidExpressionException("括号不匹配");
            //弹出 '('
            opStack.pop();
            //处理括号外面的负号，例如 -(2+3)
            while (!opStack.empty() && opStack.top() == '!') {
                //如果数字栈为空，说明括号里没东西，抛异常拦截
                if (numStack.empty()) {
                    throw InvalidExpressionException("括号内缺少操作数");
                }
                BigInteger temp = numStack.top();
                numStack.pop();
                temp = temp * BigInteger(-1);
                numStack.push(temp);
                opStack.pop();
            }

            expectOperand = false; // 括号后面是一个整体，期待运算符
        }
        //处理加减乘除
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (c == '-' && expectOperand) {
                opStack.push('!'); //一元负号
            }
            //处理一元正号，直接忽略
            else if (c == '+' && expectOperand) {
                //什么都不做，继续往后读数字
            }
            else {
                //二元运算符逻辑
                while (!opStack.empty() && opStack.top() != '(' &&
                    getPriority(opStack.top()) >= getPriority(c)) {
                    applyOp();
                }
                opStack.push(c);
                expectOperand = true;
            }
        }
        //未知字符拦截兜底
        else {
            throw InvalidExpressionException("包含未知字符 '" + string(1, c) + "'");
        }
    }
    //表达式扫描完毕，把剩余的符号全部算完
    while (!opStack.empty()) {
        if (opStack.top() == '(') throw InvalidExpressionException("括号不匹配");
        applyOp();
    }
    if (numStack.size() != 1) throw InvalidExpressionException("最终结果异常");
    return numStack.top();
}
