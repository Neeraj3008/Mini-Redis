#ifndef LOGGER_H
#define LOGGER_H

#include<string>
#include<unordered_map>
#include<chrono>
#include<vector>

#include "command_handler.h"

class Logger{
    public:
      void log(const std::string& s);
};

#endif