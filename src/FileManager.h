#pragma once
#include <string>

class FileManager {
public:
    //批量处理文件中的表达式，inputPath输入文件的相对路径或绝对路径,outputPath输出文件的相对路径或绝对路径
    static void processBatch(const std::string& inputPath, const std::string& outputPath);
};
