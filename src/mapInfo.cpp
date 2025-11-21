#include "../include/mapInfo.hpp"
#include "../include/mediaLoader.hpp"
#include <sstream>
#include <stdexcept>
#include "SDL3/SDL.h"

MapInfo::Map::Map(int id){

    // This is the media loader the map will be using
    MediaLoader loader;

    // This will be converting the strings at the beginning of each map file into colors
    MapColor mapColorer;

    // This will turn the character values in each file into a ucode character
    MapSymbol mapSymbolMaker;

    // These will be the filenames that the program will be accessing map data from
    std::ostringstream floorFilePathss;
    std::ostringstream pathFilePathss;
    std::ostringstream wallFilePathss;
    std::ostringstream layoutFilePathss;

    // Push these strings onto the following string streams
    floorFilePathss << "res/mapFiles/floors" << id << ".map";
    pathFilePathss << "res/mapFiles/walls" << id << ".map";
    wallFilePathss << "res/mapFiles/walls" << id << ".map";
    layoutFilePathss << "res/layoutFiles/map" << id << ".layout";

    // This will load a floor file. This file contains the color of the floor character and which character the floor uses
    std::vector<std::string> loadedFloorFile = loader.loadFile(floorFilePathss.str());

    // This will load a path file. This file contains the color of the path character and which character the path uses
    std::vector<std::string> loadedPathFile = loader.loadFile(pathFilePathss.str());

    // This is will load a wall file. This file contains the color of the wall character and the various symbols that will be used for the wall.
    std::vector<std::string> loadedWallFile = loader.loadFile(wallFilePathss.str());


    // These string streams will allow me to fit the correct characters with the correct 
    std::ostringstream floorSymbolss;
    std::ostringstream pathSymbolss;
    std::ostringstream wallSymbolss;
    // This will load the layout file. This file contains simple characters that represents the walls, the floors, and the paths to layout the map for the renderer
    layout = loader.loadFile(layoutFilePathss.str());
    if(loadedFloorFile.size() == 2){
        // This will assign the color of the map's floors
        colorOfFloors = mapColorer.toMapColor(loadedFloorFile[0]);
        // Since we only use one symbol for each level's floor, we assign only the next character to the floor
        floorSymbol = loadedFloorFile[1];
    }
    else{
        colorOfFloors = mapColorer.WHITE;
        floorSymbol = errorCharacter;
    }

    // This will assign the color of the map's walls
    colorOfWalls = mapColorer.toMapColor(loadedWallFile[0]);

    // This will assign the color of the map's paths
    colorOfPaths = mapColorer.toMapColor(loadedPathFile[0]);

    

    // Since we only use one symbol for each level's path(s), we assign only the next character to the path(s)
    pathSymbol = loadedPathFile[1];

    // We use multiple symbols for the walls (different corners, etc.), we will use this loop to then assign each wall Symbol a character
    for(int i = 1; i < loadedWallFile.size(); i++){
        wallSymbols.push_back(loadedWallFile[i]);
    }

    // If an appropriate number of wall sybmbols 
    
}


SDL_Color MapInfo::MapColor::toMapColor(std::string name){
    MapColor color;
    if(name == "RED") return color.RED;
    else if(name == "BLUE") return color.BLUE;
    else if(name == "WHITE") return color.WHITE;
}

std::string MapInfo::MapSymbol::getUCode(std::string ucodeName){
    std::ostringstream uCodess;
    uCodess << u8"\u0000" << ucodeName;

    return uCodess.str();
}