#include "BigInteger.h"
#include <algorithm> //用于std::max,std::reverse
#include "ExceptionHandler.h"
using namespace std;

//辅助函数

//去除高位多余的零，如果全是0，则保留一个0
void BigInteger::trim() {
    // 从最高位开始，如果为0则删除
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
    //如果结果不是0，但符号丢了，强制修正为+1
    if (digits.size() == 1 && digits[0] == 0) {
        sign = 0;
    }
    else if (sign == 0) {
        sign = 1;
    }
}

//比较两个大整数的绝对值大小，如果|this|<|other|返回-1；如果相等返回0；如果|this|>|other|返回 1
int BigInteger::compareAbsolute(const BigInteger& other) const {
    //先比长度，长度长的绝对值大
    if (digits.size() != other.digits.size()) {
        return digits.size() < other.digits.size() ? -1 : 1;
    }
    //长度相同，从高位向低位逐位比较
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        if (digits[i] != other.digits[i]) {
            return digits[i] < other.digits[i] ? -1 : 1;
        }
    }
    return 0; //完全相等
}

//构造函数实现

//默认构造函数，初始化为0
BigInteger::BigInteger() {
    digits.push_back(0);
    sign = 0;
}

//从普通整数构造
BigInteger::BigInteger(long long num) {
    if (num == 0) {
        digits.push_back(0);
        sign = 0;
        return;
    }
    //单独处理 LLONG_MIN，防止取反溢出
    if (num == LLONG_MIN) {
        //利用 to_string 转换后，调用现有的字符串构造函数
        *this = BigInteger(std::to_string(num));
        return;
    }
    sign = (num > 0) ? 1 : -1;
    long long absNum = (num > 0) ? num : -num;
    while (absNum > 0) {
        digits.push_back(absNum % 10);
        absNum /= 10;
    }
}

//从字符串构造
BigInteger::BigInteger(const string& str) {
    if (str.empty()) {
        digits.push_back(0);
        sign = 0;
        return;
    }
    int start = 0;
    // 判断符号
    if (str[0] == '-') {
        sign = -1;
        start = 1;
    }
    else if (str[0] == '+') {
        sign = 1;
        start = 1;
    }
    else {
        sign = 1;
    }
    //如果只有负号没有数字，报错
    if (start == str.length()) {
        throw InvalidExpressionException("大整数格式错误：缺少数字");
    }
    //从字符串末尾开始，倒序存入digits数组
    for (int i = static_cast<int>(str.length()) - 1; i >= start; --i) {
        //严格判断，只要不是数字就直接抛出异常
        if (!isdigit(str[i])) {
            throw InvalidExpressionException("大整数包含非法字符 '" + string(1, str[i]) + "'");
        }
        digits.push_back(str[i] - '0');
    }
    trim(); //去除前导零
    if (digits.size() == 1 && digits[0] == 0) {
        sign = 0; //修正"-0"的情况
    }
}

//比较运算符实现

bool BigInteger::operator==(const BigInteger& other) const {
    return sign == other.sign && digits == other.digits;
}

bool BigInteger::operator!=(const BigInteger& other) const {
    return !(*this == other);
}

bool BigInteger::operator<(const BigInteger& other) const {
    //符号不同，负数小
    if (sign != other.sign) return sign < other.sign;
    //同为负数，绝对值大的反而小
    if (sign == -1) return compareAbsolute(other) > 0;
    //同为正数，绝对值大的大
    return compareAbsolute(other) < 0;
}

bool BigInteger::operator>(const BigInteger& other) const {
    return other < *this;
}

bool BigInteger::operator<=(const BigInteger& other) const {
    return (*this < other) || (*this == other);
}

bool BigInteger::operator>=(const BigInteger& other) const {
    return (*this > other) || (*this == other);
}

bool BigInteger::isZero() const {
    return sign == 0;
}

//基础运算实现

//绝对值加法
BigInteger BigInteger::addAbsolute(const BigInteger& other) const {
    BigInteger res;
    res.digits.clear();
    res.sign = 1;
    int carry = 0; //进位
    int n = static_cast<int>(max(this->digits.size(), other.digits.size()));

    for (int i = 0; i < n || carry > 0; ++i) {
        int sum = carry;
        if (i < this->digits.size()) sum += this->digits[i];
        if (i < other.digits.size()) sum += other.digits[i];

        res.digits.push_back(sum % 10); //当前位
        carry = sum / 10;               //进位
    }
    return res;
}

//绝对值减法
BigInteger BigInteger::subAbsolute(const BigInteger& other) const {
    BigInteger res;
    res.digits.clear();
    res.sign = 1;
    int borrow = 0; //借位
    for (int i = 0; i < this->digits.size(); ++i) {
        int diff = this->digits[i] - borrow;
        if (i < other.digits.size()) diff -= other.digits[i];

        if (diff < 0) {
            diff += 10;
            borrow = 1; //产生借位
        }
        else {
            borrow = 0;
        }
        res.digits.push_back(diff);
    }
    res.trim();
    return res;
}

BigInteger BigInteger::operator+(const BigInteger& other) const {
    //处理0的情况
    if (this->isZero()) return other;
    if (other.isZero()) return *this;

    BigInteger res;
    if (sign == other.sign) {
        //同号相加：绝对值相加，符号不变
        res = this->addAbsolute(other);
        res.sign = sign;
    }
    else {
        //异号相加：转为绝对值相减
        if (compareAbsolute(other) >= 0) {
            res = this->subAbsolute(other);
            res.sign = sign; //符号随绝对值大的
        }
        else {
            res = other.subAbsolute(*this);
            res.sign = other.sign;
        }
    }
    res.trim();
    return res;
}

BigInteger BigInteger::operator-(const BigInteger& other) const {
    //减法相当于加上一个相反数
    BigInteger negOther = other;
    if (!negOther.isZero()) {
        negOther.sign = -negOther.sign;
    }
    return *this + negOther;
}

//原版纯竖式乘法
BigInteger BigInteger::multiplyBasic(const BigInteger& other) const {
    if (this->isZero() || other.isZero()) return BigInteger(0);

    BigInteger res;
    res.digits.assign(this->digits.size() + other.digits.size(), 0);
    res.sign = this->sign * other.sign;

    for (int i = 0; i < this->digits.size(); ++i) {
        for (int j = 0; j < other.digits.size(); ++j) {
            res.digits[i + j] += this->digits[i] * other.digits[j];
        }
    }

    int carry = 0;
    for (int i = 0; i < res.digits.size(); ++i) {
        int sum = res.digits[i] + carry;
        res.digits[i] = sum % 10;
        carry = sum / 10;
    }

    if (carry > 0) res.digits.push_back(carry);
    res.trim();
    return res;
}

BigInteger BigInteger::operator*(const BigInteger& other) const {
    //如果位数超过64位，启用Karatsuba分治算法
    if (this->digits.size() > 64 && other.digits.size() > 64) {
        return this->karatsubaMultiply(other);
    }
    //否则，使用底层的普通竖式乘法
    return this->multiplyBasic(other);
}

BigInteger BigInteger::operator/(const BigInteger& other) const {
    if (other.isZero()) {
        throw DivisionByZeroException();
    }
    if (this->isZero()) return BigInteger(0);
    // 如果被除数绝对值小于除数绝对值，直接得0
    if (compareAbsolute(other) < 0) return BigInteger(0);
    BigInteger absThis = *this; absThis.sign = 1;
    BigInteger absOther = other; absOther.sign = 1;
    BigInteger quotient; //商
    quotient.digits.assign(absThis.digits.size(), 0);
    quotient.sign = sign * other.sign; //决定商的符号
    //采用“按位长除法”模拟
    BigInteger remainder(0); //余数
    //从被除数的最高位开始向下遍历
    for (int i = static_cast<int>(absThis.digits.size()) - 1; i >= 0; --i) {
        if (!remainder.isZero()) {
            remainder.digits.insert(remainder.digits.begin(), 0);
        }
        remainder.digits[0] = absThis.digits[i];

        //在比较和减法前，必须确保remainder是正数
        remainder.sign = 1;

        remainder.trim();

        int count = 0;
        while (remainder >= absOther) {
            remainder = remainder - absOther;
            count++;
        }
        quotient.digits[i] = count;
    }
    quotient.trim();
    return quotient;
}

BigInteger BigInteger::operator%(const BigInteger& other) const {
    if (other.isZero()) {
        throw DivisionByZeroException();
    }
    //使用公式：a%b=a-(a/b)*b
    BigInteger q = *this / other;
    BigInteger r = *this - q * other;
    if (!r.isZero()) {
        r.sign = sign;
    }
    return r;
}

//快速幂
BigInteger BigInteger::fastPower(long long exp) const {
    if (exp < 0) {
        throw InvalidExpressionException("快速幂暂不支持负数指数(会变成小数)");
    }
    if (exp == 0) {
        //任何非0数的0次方都是1
        return BigInteger(1);
    }
    BigInteger base = *this;
    BigInteger res(1);

    while (exp > 0) {
        if (exp % 2 == 1) { //如果指数是奇数
            res = res * base;
        }
        base = base * base; //底数平方
        exp /= 2;           //指数除以2
    }
    return res;
}

//最大公约数
BigInteger BigInteger::gcd(BigInteger a, BigInteger b) {
    //保证a和b都是正数进行辗转相除
    if (a.sign == -1) a.sign = 1;
    if (b.sign == -1) b.sign = 1;
    while (!b.isZero()) {
        BigInteger r = a % b;
        a = b;
        b = r;
    }
    return a;
}

//输出模块
ostream& operator<<(ostream& os, const BigInteger& obj) {
    if (obj.sign == -1) {
        os << "-"; //负数先打印符号
    }
    //从高位向低位打印
    for (int i = static_cast<int>(obj.digits.size()) - 1; i >= 0; --i) {
        os << obj.digits[i];
    }
    return os;
}

//Karatsuba分治乘法实现

//获取低m位
BigInteger BigInteger::getLow(int m) const {
    BigInteger res;
    res.digits.clear();
    res.sign = this->sign; //符号跟原数一致
    //如果原数长度小于等于m，直接返回原数
    if (this->digits.size() <= m) {
        res = *this;
        return res;
    }
    //截取前m位 (小端存储)
    for (int i = 0; i < m; ++i) {
        res.digits.push_back(this->digits[i]);
    }
    res.trim();
    return res;
}

//获取高位部分
BigInteger BigInteger::getHigh(int m) const {
    BigInteger res;
    res.digits.clear();
    res.sign = this->sign;
    //如果原数长度小于等于m，说明没有高位，返回0
    if (this->digits.size() <= m) {
        return BigInteger(0);
    }
    //截取从下标m到末尾的部分
    for (int i = m; i < this->digits.size(); ++i) {
        res.digits.push_back(this->digits[i]);
    }
    res.trim();
    return res;
}

//左移
BigInteger BigInteger::shiftLeft(int m) const {
    if (this->isZero()) return BigInteger(0);
    BigInteger res = *this;
    //在头部插入m个0，相当于乘以10^m
    res.digits.insert(res.digits.begin(), m, 0);
    return res;
}

//核心算法：Karatsuba递归
BigInteger BigInteger::karatsubaMultiply(const BigInteger& other) const {
    // 【递归出口】如果位数较短（小于 64 位），普通乘法更快，直接返回
    if (this->digits.size() < 64 || other.digits.size() < 64) {
        return this->multiplyBasic(other);
    }
    //【算法本体】
    //取绝对值最大的长度的一半作为拆分点m
    BigInteger absThis = *this; absThis.sign = 1;
    BigInteger absOther = other; absOther.sign = 1;
    int m = static_cast<int>(std::max(absThis.digits.size(), absOther.digits.size()) / 2);
    //拆分出 X1, X0, Y1, Y0
    BigInteger X1 = absThis.getHigh(m);
    BigInteger X0 = absThis.getLow(m);
    BigInteger Y1 = absOther.getHigh(m);
    BigInteger Y0 = absOther.getLow(m);
    //递归计算三步
    //Z2=X1*Y1
    BigInteger Z2 = X1.karatsubaMultiply(Y1);
    //Z0=X0*Y0
    BigInteger Z0 = X0.karatsubaMultiply(Y0);
    //Z1=(X1+X0)*(Y1+Y0)-Z2-Z0
    BigInteger Z1 = (X1 + X0).karatsubaMultiply(Y1 + Y0) - Z2 - Z0;
    //合并结果：Z2*10^(2m)+Z1*10^m+Z0
    BigInteger result = Z2.shiftLeft(2 * m) + Z1.shiftLeft(m) + Z0;
    //恢复符号
    if (this->sign * other.sign < 0) {
        result.sign = -1;
    }
    else {
        result.sign = 1;
    }
    if (result.isZero()) result.sign = 0;
    return result;
}
