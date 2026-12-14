#include "FileManager.h"
#include "ExpressionEvaluator.h"
#include "BigInteger.h"
#include <fstream>
#include <iostream>
#include <exception>
using namespace std;

void FileManager::processBatch(const string& inputPath, const string& outputPath) {
    //打开输入文件
    ifstream fin(inputPath);
    if (!fin.is_open()) {
        cout << "【错误】无法打开输入文件，请检查路径是否正确: " << inputPath << endl;
        return;
    }
    //创建并打开输出文件
    ofstream fout(outputPath);
    if (!fout.is_open()) {
        cout << "【错误】无法创建输出文件，请检查目标文件夹是否存在: " << outputPath << endl;
        fin.close();
        return;
    }
    cout << "正在批量处理文件，请稍候..." << endl;
    ExpressionEvaluator evaluator;
    string line;
    int lineNum = 1; //记录当前行号
    fout << "=========================================\n";
    fout << "           批量计算测试结果输出\n";
    fout << "=========================================\n\n";
    //逐行读取输入文件
    while (getline(fin, line)) {
        //跳过空行
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        fout << "第 " << lineNum << " 行 -> 表达式: " << line << "\n";
        //进行计算，并捕获异常
        try {
            BigInteger result = evaluator.evaluate(line);
            fout << "           结果: " << result << "\n\n";
        }
        catch (const exception& e) {
            //如果某一行出错了把错误写进文件里
            fout << "           " << e.what() << "\n\n";
        }
        lineNum++;
    }
    //收尾工作
    fin.close();
    fout.close();
    cout << "批量处理完成！成功处理 " << (lineNum - 1) << " 行表达式。" << endl;
    cout << "请前往查看输出结果: " << outputPath << endl;
}
