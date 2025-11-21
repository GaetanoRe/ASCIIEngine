#pragma once
#include<SDL3/SDL.h>
#include "mediaLoader.hpp"

namespace MapInfo{
    const std::string errorCharacter = u8"\u241B";

    class Map{
        public:
            Map(int id);
            ~Map();
            void readMapData();
            std::string getFloorSymbol();
            std::string getPathSymbol();
            std::vector<std::string> getLayout();
            SDL_Color getColorWalls();
            SDL_Color getColorFloors();
            SDL_Color getPathColors();

        private:
            std::string floorSymbol;
            std::string pathSymbol;
            std::vector<std::string> wallSymbols;
            std::vector<std::string> layout;
            SDL_Color colorOfWalls;
            SDL_Color colorOfFloors;
            SDL_Color colorOfPaths;
    };

    class MapColor{
        public:
            const SDL_Color BLUE = {0, 255, 0, 0};
            const SDL_Color RED = {255, 0, 0, 0};
            const SDL_Color WHITE = {255, 255, 255, 255};

            SDL_Color toMapColor(std::string name);
    };

    class MapSymbol{
        public:
            
            std::string getUCode(std::string ucodeName);
    };
};