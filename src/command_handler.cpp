#include "command_handler.h"
#include "logger.h"
#include <iostream>
#include <sstream>
#include <vector>

CommandHandler::CommandHandler(Database& database) : db(database){

}
void CommandHandler::execute(const std::string& input){
    std::stringstream ss(input);

    std::string command;
    ss>>command;
    Logger logger;

    if (command == "SET") {
        std::string key, value;
        ss >> key >> value;

        db.set(key, value);
        std::cout << "OK" << std::endl;
        logger.log("Data Inserted");
    }
        else if (command == "GET") {
        std::string key;
        ss >> key;

        std::string result = db.get(key);
        std::cout << result << std::endl;
        logger.log("Data fetched");
    }
    else if (command == "DEL") {
        std::string key;
        ss >> key;

        std::cout << db.del(key) << std::endl;
        logger.log("Data deleted");
    }
    else if (command == "EXISTS") {
        std::string key;
        ss >> key;

        std::cout << db.exists(key) << std::endl;
    }
    else if (command == "APPEND") {
        std::string key, value;
        ss >> key >> value;

        db.append(key, value);
        std::cout << "OK" << std::endl;
        logger.log("Data Appended");
    }
    else if (command == "EXIT") {
        std::cout << "Exiting Mini-Redis..." << std::endl;
        logger.log("BYE BYE");
    }

    else {
        std::cout << "Unknown command" << std::endl;
        logger.log("ERROR");
    }
}