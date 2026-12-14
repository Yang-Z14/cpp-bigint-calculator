#include <iostream>
#include <string>
#include <vector>
#include <chrono>     //用于性能测试计时
#include <random>     //用于生成随机大数
#include <windows.h>  //用于system("cls")和system("pause")

//引入头文件
#include "BigInteger.h"
#include "ExpressionEvaluator.h"
#include "FileManager.h"
#include "ExceptionHandler.h"

using namespace std;

//辅助函数

//打印主菜单
void showMenu() {
    system("cls"); //清屏
    cout << "========================================================\n";
    cout << "           高精度大整数运算器 (BigInteger)              \n";
    cout << "========================================================\n";
    cout << "  1. 键盘输入表达式计算 (支持多位数、加减乘除、括号)\n";
    cout << "  2. 从文件批量读取表达式计算 (处理测试数据)\n";
    cout << "  3. 扩展运算 (快速幂 / 最大公约数)\n";
    cout << "  4. 算法性能测试 (不同位数乘法耗时分析)\n";
    cout << "  0. 退出程序\n";
    cout << "========================================================\n";
    cout << "请输入选项 (0-4): ";
}

//生成指定位数的随机大整数字符串（首位不为0）
string generateRandomBigInt(int length) {
    string res = "";
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis1(1, 9);
    res += to_string(dis1(gen)); //首位1-9
    uniform_int_distribution<> dis0(0, 9);
    for (int i = 1; i < length; ++i) {
        res += to_string(dis0(gen)); //后续位0-9
    }
    return res;
}

//性能测试函数
void runPerformanceTest() {
    system("cls");
    cout << "====== 算法性能测试 (普通竖式 vs Karatsuba分治) ======\n";
    cout << "正在生成随机大数并测试，请稍候...\n\n";
    cout << "数据位数\t普通竖式(ms)\t混合算法(ms)\n";
    cout << "----------------------------------------------------\n";
    vector<int> lengths = { 100, 500, 1000, 2000, 5000 };
    for (int len : lengths) {
        string s1 = generateRandomBigInt(len);
        string s2 = generateRandomBigInt(len);
        BigInteger a(s1);
        BigInteger b(s2);
        //测试纯普通竖式乘法
        auto start1 = chrono::high_resolution_clock::now();
        BigInteger res1 = a.multiplyBasic(b); //强制调用普通竖式
        auto end1 = chrono::high_resolution_clock::now();
        double timeNormal = chrono::duration<double, milli>(end1 - start1).count();
        //测试混合算法（触发Karatsuba）
        auto start2 = chrono::high_resolution_clock::now();
        BigInteger res2 = a * b;
        auto end2 = chrono::high_resolution_clock::now();
        double timeMixed = chrono::duration<double, milli>(end2 - start2).count();
        //校验结果
        if (res1 != res2) {
            cout << "【警告】计算结果不一致！算法有 Bug！\n";
        }
        cout << len << "\t\t" << timeNormal << "\t\t" << timeMixed << "\n";
    }

    //比较不同运算类型
    cout << "\n\n====== 比较不同运算类型的耗时 (测试规模: 2000位 vs 500位) ======\n";
    string s3 = generateRandomBigInt(2000); //2000位
    string s4 = generateRandomBigInt(500);  //500位
    BigInteger a(s3);
    BigInteger b(s4);
    //测试加法
    auto startAdd = chrono::high_resolution_clock::now();
    BigInteger resAdd = a + b;
    auto endAdd = chrono::high_resolution_clock::now();
    double timeAdd = chrono::duration<double, milli>(endAdd - startAdd).count();
    //测试减法
    auto startSub = chrono::high_resolution_clock::now();
    BigInteger resSub = a - b;
    auto endSub = chrono::high_resolution_clock::now();
    double timeSub = chrono::duration<double, milli>(endSub - startSub).count();
    //测试乘法
    auto startMul = chrono::high_resolution_clock::now();
    BigInteger resMul = a * b;
    auto endMul = chrono::high_resolution_clock::now();
    double timeMul = chrono::duration<double, milli>(endMul - startMul).count();
    //测试除法
    auto startDiv = chrono::high_resolution_clock::now();
    BigInteger resDiv = a / b;
    auto endDiv = chrono::high_resolution_clock::now();
    double timeDiv = chrono::duration<double, milli>(endDiv - startDiv).count();
    cout << "加法耗时: " << timeAdd << " ms\n";
    cout << "减法耗时: " << timeSub << " ms\n";
    cout << "乘法耗时: " << timeMul << " ms\n";
    cout << "除法耗时: " << timeDiv << " ms\n";
    cout << "\n测试完成！\n";
    cout << "请按回车键返回主菜单..." << endl;
    cin.ignore(10000, '\n');
    cin.get();
}

//主函数

int main() {
    ExpressionEvaluator evaluator;
    string expr;

    while (true) {
        showMenu();
        int choice;
        cin >> choice;
        //处理输入非数字导致的死循环
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "输入非法，请按回车重新选择...\n";
            system("pause");
            continue;
        }
        if (choice == 0) {
            cout << "感谢使用，再见！\n";
            break;
        }
        switch (choice) {
        case 1: {
            system("cls");
            cout << "====== 键盘输入表达式计算 ======\n";
            cout << "请输入表达式 (输入 exit 返回主菜单):\n";
            cin.ignore(); //清除之前的换行符
            while (getline(cin, expr)) {
                if (expr == "exit") break;
                if (expr.empty()) continue;
                try {
                    BigInteger result = evaluator.evaluate(expr);
                    cout << "结果: " << result << "\n\n";
                }
                catch (const BigIntException& e) {
                    cout << e.what() << "\n\n"; //统一捕获自定义的异常
                }
                catch (const exception& e) {
                    cout << "系统异常: " << e.what() << "\n\n";
                }
                cout << "请输入表达式 (输入 exit 返回主菜单): ";
            }
            break;
        }
        case 2: {
            system("cls");
            cout << "====== 从文件批量读取计算 ======\n";
            string inPath, outPath;
            cin.ignore(); //清理之前的换行符
            cout << "请输入输入文件路径 (直接回车默认使用 ../测试数据/input.txt): ";
            getline(cin, inPath);
            if (inPath.empty()) {
                inPath = "../测试数据/input.txt";
            }
            cout << "请输入输出文件路径 (直接回车默认使用 ../实验结果/output.txt): ";
            getline(cin, outPath);
            if (outPath.empty()) {
                outPath = "../实验结果/output.txt";
            }
            cout << "\n正在处理文件..." << endl;
            try {
                //调用FileManager处理文件
                FileManager::processBatch(inPath, outPath);
            }
            catch (const exception& e) {
                cout << "文件处理发生异常: " << e.what() << "\n";
            }
            system("pause");
            break;
        }
        case 3: {
            system("cls");
            cout << "====== 扩展运算演示 ======\n";
            cout << "请选择运算类型:\n";
            cout << "  1. 快速幂 (A 的 B 次方)\n";
            cout << "  2. 最大公约数 (GCD)\n";
            cout << "请输入 (1/2): ";
            int subChoice;
            cin >> subChoice;
            //检查非法输入（如输入了字母）
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "输入非法，请输入数字 1 或 2！\n";
                system("pause");
                break;
            }
            if (subChoice == 1) {
                string baseStr;
                long long exp;
                cout << "请输入底数 A (大整数): ";
                cin >> baseStr;
                cout << "请输入指数 B (整数): ";
                cin >> exp;
                //拦截非法字符输入
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "错误：指数必须为整数！\n";
                    system("pause");
                    break;
                }
                try {
                    BigInteger a(baseStr);
                    cout << "结果: " << a.fastPower(exp) << "\n";
                }
                catch (const exception& e) {
                    cout << "计算出错: " << e.what() << "\n";
                }
            }
            else if (subChoice == 2) {
                string strA, strB;
                cout << "请输入第一个数 A: ";
                cin >> strA;
                cout << "请输入第二个数 B: ";
                cin >> strB;
                try {
                    BigInteger a(strA), b(strB);
                    cout << "最大公约数: " << BigInteger::gcd(a, b) << "\n";
                }
                catch (const exception& e) {
                    cout << "计算出错: " << e.what() << "\n";
                }
            }
            else {
                cout << "非法输入！\n";
            }
            system("pause");
            break;
        }
        case 4: {
            runPerformanceTest();
            break;
        }
        default:
            cout << "输入选项不存在，请重新选择...\n";
            system("pause");
            break;
        }
    }
    return 0;
}
