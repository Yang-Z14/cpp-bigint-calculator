#pragma once
#include <iostream>
#include <vector>
#include <string>

class BigInteger {
private:
    //存储大整数的每一位数字,采用小端存储
    std::vector<int> digits;
    //符号位：1表示正数，-1表示负数，0表示数值为0
    int sign;
    //辅助函数：去掉结果前面多余的前导零
    void trim();
    //绝对值比较
    int compareAbsolute(const BigInteger& other) const;
    //绝对值加减法
    BigInteger addAbsolute(const BigInteger& other) const;
    BigInteger subAbsolute(const BigInteger& other) const;
    //Karatsuba辅助函数
    //获取低m位
    BigInteger getLow(int m) const;
    //获取高位部分
    BigInteger getHigh(int m) const;
    //左移m位
    BigInteger shiftLeft(int m) const;
    //Karatsuba核心分治乘法
    BigInteger karatsubaMultiply(const BigInteger& other) const;

public:
    BigInteger();
    BigInteger(long long num);
    BigInteger(const std::string& str);

    // 大小比较
    bool operator<(const BigInteger& other) const;
    bool operator>(const BigInteger& other) const;
    bool operator==(const BigInteger& other) const;
    bool operator!=(const BigInteger& other) const;
    bool operator<=(const BigInteger& other) const;
    bool operator>=(const BigInteger& other) const;

    // 基础运算
    BigInteger operator+(const BigInteger& other) const;
    BigInteger operator-(const BigInteger& other) const;
    BigInteger operator*(const BigInteger& other) const;
    BigInteger operator/(const BigInteger& other) const;
    BigInteger operator%(const BigInteger& other) const;
    //快速幂
    BigInteger fastPower(long long exp) const;
    //最大公约数
    static BigInteger gcd(BigInteger a, BigInteger b);
    //纯竖式乘法底层实现
    BigInteger multiplyBasic(const BigInteger& other) const;

    // 输入输出模块
    friend std::ostream& operator<<(std::ostream& os, const BigInteger& obj);

    bool isZero() const;
};
