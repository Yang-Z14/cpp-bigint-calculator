# 高精度大整数运算器（C++17）

基于 `std::vector<int>` 自主实现的大整数计算与控制台程序。核心计算不调用语言内置大整数能力，也不依赖第三方大数库。

本项目为 C++ 课程设计，包含大整数四则运算、带括号表达式解析、Karatsuba 分治乘法、快速幂、最大公约数、文件批量处理和性能测试。

## 功能

- 支持千位以上十进制整数的正负号处理、比较、加、减、乘、整除和取模。
- 使用小端数组存储十进制位，支持运算符重载。
- 使用双栈与调度场算法解析含括号四则表达式。
- 支持一元正负号、连续负号以及形如 `-(2 + 3)` 的括号取反。
- 实现竖式乘法与 Karatsuba 分治乘法混合方案，64 位为切换阈值。
- 实现快速幂、最大公约数、自定义异常、文件批量计算和性能测试。

## 目录结构

```text
.
├── CMakeLists.txt
├── examples/
│   └── input.txt
├── src/
│   ├── BigInteger.h / BigInteger.cpp
│   ├── ExpressionEvaluator.h / ExpressionEvaluator.cpp
│   ├── FileManager.h / FileManager.cpp
│   ├── ExceptionHandler.h
│   └── main.cpp
└── tests/
    └── bigint_tests.cpp
```

## 构建与测试

环境：Windows 10/11、Visual Studio 2022（MSVC）、CMake 3.16+。

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

当前版本在 MSVC 19.41、Release x64 下无警告编译，`bigint_tests` 的 53 项检查全部通过。

## 运行

```powershell
.\build\Release\bigint_calculator.exe
```

主菜单支持：

1. 键盘输入表达式计算
2. 从文件批量读取表达式计算
3. 快速幂与最大公约数
4. 不同位数乘法性能测试

批量输入示例见 `examples/input.txt`。

## 核心设计

- `BigInteger`：以 `std::vector<int>` 倒序保存十进制位，`sign` 保存符号；实现比较、加减乘除、取模和异常处理。
- `ExpressionEvaluator`：使用操作数栈与运算符栈，通过 `expectOperand` 状态区分一元和二元运算符。
- 乘法优化：小规模使用竖式乘法，大规模进入 Karatsuba 分治；分治递归出口仍回退到竖式乘法。
- 复杂度：竖式乘法与逐位长除法为 `O(n²)`，Karatsuba 为 `O(n^1.585)`。

## 本地复测结果

在 Release x64 下对 5000 位随机整数乘法复测 4 次：

- 普通竖式乘法：约 16.79–17.54 ms
- Karatsuba 混合算法：约 14.11–15.52 ms
- 平均耗时降低约 14%

单次计时会受随机输入、编译器和机器负载影响，以上数据只用于观察趋势。

## 已知限制

- 每位仅存储 0–9，未采用 `10^9` 等更高进制压缩，内存与循环常数仍有优化空间。
- 长除法通过逐位试商实现，较大规模下明显慢于加减法。
- 交互程序当前以 Windows 控制台为主。

## 开发说明

开发过程中使用 AI 辅助梳理类结构、排查调试问题；最终修改与边界行为通过人工复核和 `tests/bigint_tests.cpp` 自检确认。
