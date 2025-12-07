#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>

// Parse command-line arguments and set minutes/seconds
bool parseArgs(int argc, char *argv[], int &minutes, int &seconds);

// Open the first TTF/TTC font found in a folder
TTF_Font *openAnyFont(const std::string &folder, int size);
