#include "../include/mediaLoader.hpp"
#include <fstream>
#include <iostream>
#include<stdexcept>

std::vector<std::string> MediaLoader::loadFile(std::string fileLoc){
    std::ifstream fileToLoad(fileLoc);
    std::string line;
    std::vector<std::string> contents;
    int i = 0;

    if(!fileToLoad){
        throw std::runtime_error("ERROR: Cannot find and open " + fileLoc);
    }
    else{
        while(std::getline(fileToLoad, line, '\n')){
            contents.push_back(line);
        }
    }

    return contents;
}

int MediaLoader::strToNum(std::string value){
    int total = 0;
    int currentPlace = 1;
    for(int i = value.size(); i != -1 ; i--){
        if(isdigit(value[i])){
            total += (value[i] -  * currentPlace;
        }
    }
}