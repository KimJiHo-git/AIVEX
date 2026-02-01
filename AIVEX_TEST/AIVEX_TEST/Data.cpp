#include "pch.h"
#include "Data.h"

#include <fstream>
#include <sstream>

void Data::CreateDefaultOptionFile(const std::string& path)
{
    std::ofstream ofs(path);
    ofs << "ImagePath=C:\\Images\n";
    ofs << "KernelSize=3\n";
    ofs << "OutputPath=C:\\Images\\Result\n";
}

std::string Data::GetExeDir()
{
    char path[MAX_PATH] = { 0 };
    GetModuleFileName(nullptr, path, MAX_PATH);

    std::string exePath = path;
    size_t pos = exePath.find_last_of("\\/");
    return exePath.substr(0, pos);
}

bool Data::LoadOptionFile(const std::string& path, OptionData& opt)
{
    std::ifstream ifs(path);
    if (!ifs.is_open())
        return false;

    std::string line;
    while (std::getline(ifs, line))
    {
        size_t pos = line.find('=');
        if (pos == std::string::npos)
            continue;

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        if (key == "ImagePath")
            opt.imagePath = value;
        else if (key == "KernelSize")
            opt.kernelSize = std::stoi(value);
        else if (key == "OutputPath")
            opt.outputPath = value;
    }
    return true;
}