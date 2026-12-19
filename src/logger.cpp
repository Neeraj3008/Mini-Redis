#include "logger.h"


#include "database.h"
#include<iostream>
#include<optional>
#include<algorithm>
#include<sstream>



void Logger::log(const std::string& s){
    std:: string logs = "[INFO] " + s;
    std::cout << logs << std::endl;

}