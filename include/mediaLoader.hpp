#pragma once
#include<vector>
#include<string>



class MediaLoader {
    public:
        std::vector<std::string> loadFile(std::string fileLoc);
        int strToNum(std::string value);
};