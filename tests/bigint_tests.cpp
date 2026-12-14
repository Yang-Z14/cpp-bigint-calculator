#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "BigInteger.h"
#include "ExceptionHandler.h"
#include "ExpressionEvaluator.h"
#include "FileManager.h"

using namespace std;

namespace {

int passed = 0;
int failed = 0;

string toText(const BigInteger& value) {
    ostringstream out;
    out << value;
    return out.str();
}

void check(bool condition, const string& name) {
    if (condition) {
        ++passed;
    } else {
        ++failed;
        cerr << "FAIL: " << name << '\n';
    }
}

void checkEquals(const BigInteger& actual, const string& expected, const string& name) {
    check(toText(actual) == expected, name + " (got " + toText(actual) + ")");
}

template <typename Func>
void checkThrows(Func func, const string& name) {
    try {
        func();
        check(false, name + " did not throw");
    } catch (const exception&) {
        check(true, name);
    }
}

}  // namespace

int main(int argc, char** argv) {
    const string outputDir = argc > 1 ? argv[1] : ".";

    // Construction, normalization, and comparison
    checkEquals(BigInteger(), "0", "default constructor");
    checkEquals(BigInteger("0000"), "0", "leading zero normalization");
    checkEquals(BigInteger("-0"), "0", "negative zero normalization");
    checkEquals(BigInteger("+00123"), "123", "leading plus and zeros");
    checkEquals(BigInteger("-9223372036854775808"), "-9223372036854775808", "LLONG_MIN string");
    check(BigInteger("-100") < BigInteger("-5"), "negative comparison");
    check(BigInteger("-5") < BigInteger("0"), "negative less than zero");
    check(BigInteger("0") < BigInteger("5"), "zero less than positive");
    check(BigInteger("100") > BigInteger("5"), "positive comparison");

    checkEquals(BigInteger(""), "0", "empty BigInteger string");
    checkThrows([] { BigInteger("-"); }, "sign without digits");
    checkThrows([] { BigInteger("12a3"); }, "invalid BigInteger character");

    // Addition and subtraction
    checkEquals(BigInteger("99999999999999999999") + BigInteger("1"),
                "100000000000000000000", "addition carry");
    checkEquals(BigInteger("100000000000000000000") - BigInteger("1"),
                "99999999999999999999", "subtraction borrow");
    checkEquals(BigInteger("-5") + BigInteger("3"), "-2", "mixed sign addition");
    checkEquals(BigInteger("5") + BigInteger("-8"), "-3", "mixed sign addition reversed");
    checkEquals(BigInteger("-7") - BigInteger("-2"), "-5", "negative subtraction");

    // Multiplication and Karatsuba agreement
    checkEquals(BigInteger("-123456789") * BigInteger("987654321"),
                "-121932631112635269", "signed multiplication");
    checkEquals(BigInteger("12345678901234567890") * BigInteger("0"),
                "0", "zero multiplication");

    const string factorA =
        "1234567890123456789012345678901234567890123456789012345678901234567890";
    const string factorB =
        "9876543210987654321098765432109876543210987654321098765432109876543210";
    const BigInteger a(factorA);
    const BigInteger b(factorB);
    checkEquals(a * b, toText(a.multiplyBasic(b)), "Karatsuba matches schoolbook");

    // Division, remainder, and error path
    checkEquals(BigInteger("123456789") / BigInteger("1000"),
                "123456", "large division");
    checkEquals(BigInteger("123456789") % BigInteger("1000"),
                "789", "large remainder");
    checkEquals(BigInteger("-123456789") / BigInteger("1000"),
                "-123456", "negative division");
    checkEquals(BigInteger("-100") % BigInteger("7"),
                "-2", "negative remainder sign");
    checkThrows([] { (void)(BigInteger("10") / BigInteger("0")); },
                "division by zero");
    checkThrows([] { (void)(BigInteger("10") % BigInteger("0")); },
                "modulo by zero");

    // Extended operations
    checkEquals(BigInteger("2").fastPower(0), "1", "power zero");
    checkEquals(BigInteger("2").fastPower(10), "1024", "power positive");
    checkEquals(BigInteger("-3").fastPower(5), "-243", "power negative base");
    checkThrows([] { (void)BigInteger("2").fastPower(-1); }, "negative exponent");
    checkEquals(BigInteger::gcd(BigInteger("48"), BigInteger("180")),
                "12", "gcd");
    checkEquals(BigInteger::gcd(BigInteger("-48"), BigInteger("180")),
                "12", "gcd with negative");
    checkEquals(BigInteger::gcd(
                    BigInteger("37037036703703703670"),
                    BigInteger("86419752308641975230")),
                "12345678901234567890", "large gcd");

    // Expression parser and evaluator
    ExpressionEvaluator evaluator;
    checkEquals(evaluator.evaluate("1 + 2 * 3"), "7", "operator precedence");
    checkEquals(evaluator.evaluate("(1 + 2) * 3"), "9", "parentheses");
    checkEquals(evaluator.evaluate("10 - -20 * 3"), "70", "unary minus after operator");
    checkEquals(evaluator.evaluate("5 * (-3)"), "-15", "parenthesized negative number");
    checkEquals(evaluator.evaluate("--5"), "5", "consecutive unary minus");
    checkEquals(evaluator.evaluate("-(2 + 3)"), "-5", "negated parentheses");
    checkEquals(evaluator.evaluate("+5"), "5", "unary plus");
    checkEquals(evaluator.evaluate("1 + (2 * (3 + 4))"), "15", "nested parentheses");
    checkThrows([&] { (void)evaluator.evaluate("1 +"); }, "incomplete expression");
    checkThrows([&] { (void)evaluator.evaluate("1 2"); }, "missing operator");
    checkThrows([&] { (void)evaluator.evaluate("()"); }, "empty parentheses");
    checkThrows([&] { (void)evaluator.evaluate("-()"); }, "negated empty parentheses");
    checkThrows([&] { (void)evaluator.evaluate("(1 + 2"); }, "missing closing parenthesis");
    checkThrows([&] { (void)evaluator.evaluate("1 + 2)"); }, "extra closing parenthesis");
    checkThrows([&] { (void)evaluator.evaluate("1 / 0"); }, "expression division by zero");
    checkThrows([&] { (void)evaluator.evaluate("1 @ 2"); }, "unknown expression character");
    checkEquals(evaluator.evaluate("7 + 8"), "15", "evaluator reuse after error");

    // Batch file processing
    const string inputPath = outputDir + "/test_input.txt";
    const string batchOutputPath = outputDir + "/test_output.txt";
    {
        ofstream input(inputPath);
        input << "1 + 2 * 3\n";
        input << "10 / 0\n";
        input << "12345678901234567890 * 2\n";
    }
    FileManager::processBatch(inputPath, batchOutputPath);
    {
        ifstream output(batchOutputPath);
        ostringstream buffer;
        buffer << output.rdbuf();
        const string text = buffer.str();
        check(text.find("结果: 7") != string::npos, "batch valid expression");
        check(text.find("除数不能为零") != string::npos, "batch captured exception");
        check(text.find("24691357802469135780") != string::npos, "batch large expression");
    }

    cout << "Tests passed: " << passed << ", failed: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
