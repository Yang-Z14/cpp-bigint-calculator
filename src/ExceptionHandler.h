#pragma once
#include <exception>
#include <string>

//自定义异常基类
class BigIntException : public std::exception {
protected:
    std::string message;
public:
    BigIntException(const std::string& msg) : message(msg) {}
    //重写what()方法
    const char* what() const noexcept override {
        return message.c_str();
    }
};

//专门处理“除零异常”的子类
class DivisionByZeroException : public BigIntException {
public:
    DivisionByZeroException() : BigIntException("错误：除数不能为零！") {}
};

//专门处理“非法表达式异常”的子类
class InvalidExpressionException : public BigIntException {
public:
    InvalidExpressionException(const std::string& detail)
        : BigIntException("错误：非法表达式 -> " + detail) {}
};
