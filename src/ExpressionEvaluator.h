#pragma once
#include <string>
#include <stack>
#include "BigInteger.h"

class ExpressionEvaluator {
private:
    std::stack<BigInteger> numStack; //操作数栈
    std::stack<char> opStack;        //操作符栈
    //获取运算符优先级
    int getPriority(char op);
    //执行一次栈顶的计算（弹出一个符号，两个数，算出结果压回数字栈）
    void applyOp();
public:
    //核心计算接口：传入表达式字符串，返回大整数结果
    BigInteger evaluate(const std::string& expression);
};
