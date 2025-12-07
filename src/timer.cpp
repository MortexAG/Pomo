#include "timer.h"
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

bool parseArgs(int argc, char *argv[], int &minutes, int &seconds) {
  bool minutesSet = false;
  minutes = 25;
  seconds = 0;

  for (int i = 1; i < argc; ++i) {
    std::string flag = argv[i];

    if (flag == "-h" || flag == "--help") {
      std::cout << "Pomodoro Timer Usage:\n"
                << "  -m <minutes>    Set minutes (default 25)\n"
                << "  -s <seconds>    Set seconds (default 0)\n"
                << "  -h, --help      Show this help message\n";
      return false; // indicate help shown
    }

    if (i + 1 < argc) {
      std::string value = argv[i + 1];
      try {
        if (flag == "-m") {
          minutes = std::stoi(value);
          minutesSet = true;
        } else if (flag == "-s") {
          seconds = std::stoi(value);
        } else {
          std::cerr << "Error: Unknown argument '" << flag << "'\n";
          return false;
        }
      } catch (const std::invalid_argument &) {
        std::cerr << "Error: Value for '" << flag
                  << "' is not a valid number: " << value << "\n";
        return false;
      } catch (const std::out_of_range &) {
        std::cerr << "Error: Value for '" << flag
                  << "' is out of range: " << value << "\n";
        return false;
      }
      ++i; // skip value
    } else {
      std::cerr << "Error: Flag '" << flag << "' requires a value\n";
      return false;
    }
  }

  if (!minutesSet && seconds != 0)
    minutes = 0;

  return true;
}

TTF_Font *openAnyFont(const std::string &folder, int size) {
  for (const auto &entry : fs::directory_iterator(folder)) {
    if (entry.is_regular_file()) {
      auto path = entry.path();
      if (path.extension() == ".ttf" || path.extension() == ".ttc") {
        TTF_Font *font = TTF_OpenFont(path.string().c_str(), size);
        if (font)
          return font;
      }
    }
  }
  return nullptr;
}
