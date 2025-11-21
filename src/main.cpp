#include <iostream>
#include <sstream>
#include <cstdlib>
#include <vector>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>



// We use const expressions here to save on performance
constexpr int kScreenWidth{1280}; // Window Width
constexpr int kScreenHeight{960}; // Window Height
        


SDL_Window * gWindow{nullptr}; // Window pointer
SDL_Surface * gScreenSurface{nullptr}; // Surface constrained by window
SDL_Surface * gHelloWorld{nullptr}; // The image that will load and show on screen.
TTF_Font * font;
TTF_Font * floorFont;
SDL_Color textColor;


bool init(){
    bool success = true;
    if(!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("SDL could not initialize! SDL ERROR: %s\n", SDL_GetError());
        success = false;
    }
    else{
        // Create the window
        if(gWindow = SDL_CreateWindow("Hello SDL", kScreenWidth, kScreenHeight, 0); gWindow == nullptr){
            SDL_Log("Window failed to be created! SDL ERROR: %s\n", SDL_GetError());
            success = false;
        }
        else{
            // Get the window's Surface
            gScreenSurface = SDL_GetWindowSurface(gWindow);
        }
    }

    if(!TTF_Init()){
        SDL_Log("SDL_ttf could not be initialized...");
        success = false;
    }

    return success;
}

void close(){
    SDL_DestroySurface(gHelloWorld);

    SDL_DestroyWindow(gWindow);
    gWindow = nullptr;
    gScreenSurface = nullptr;

    TTF_Quit();
    SDL_Quit();
}




int main(){
    int exitCode = 0;

    if(!init()){
        SDL_Log("Unable to initialize program!\n");
        exitCode = 1;
    }
    else{
        bool quit = false;

        SDL_Event e;
        SDL_zero(e);
        while(!quit){
            while(SDL_PollEvent(&e)){
            if(e.type == SDL_EVENT_QUIT){
                quit = true;
            }
        }
                

        SDL_FillSurfaceRect(gScreenSurface, nullptr, SDL_MapSurfaceRGB(gScreenSurface, 0x00, 0x00, 0x00));

            SDL_UpdateWindowSurface(gWindow);
            
        }
    }

    close();


    return exitCode;
}