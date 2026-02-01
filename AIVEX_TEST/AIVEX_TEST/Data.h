#pragma once
struct OptionData
{
    std::string imagePath;
    int kernelSize = 3;
    std::string outputPath;
};

class Data
{
public:


    void CreateDefaultOptionFile(const std::string& path);
    std::string GetExeDir();
    bool LoadOptionFile(const std::string& path, OptionData& opt);
};

