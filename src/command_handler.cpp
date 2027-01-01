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
        if(db.exists(key)){
            logger.log("Data fetched");
        }
    }
    else if (command == "DEL") {
        std::string key;
        ss >> key;
        if(db.del(key)){
            std::string s = key;
            std::cout << "Deleted " + s << std::endl;
            logger.log("DELETE");
        }
        else{
            std::cout << "Not Deleted" << std::endl;
            logger.log("NO DATA");
        }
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
    else if (command == "EXPIRE") {
        std::string key;
        int seconds;

        if(!(ss >> key >> seconds)){
            std::cout << "Invalid command" << std::endl;
            logger.log("ERROR");
            return;
        }

        db.expire(key, seconds);
        std::cout << "OK" << std::endl;
        logger.log("Key expiration set");
    }
    else if (command == "TTL") {
        std::string key;
        if(!(ss >> key)){
            std::cout << "Invalid command" << std::endl;
            logger.log("ERROR");
            return;
        }

        std::cout << db.ttl(key) << std::endl;
        logger.log("TTL checked");
    }
    else if (command == "PERSIST") {
        std::string key;
        if(!(ss >> key)){
            std::cout << "Invalid command" << std::endl;
            logger.log("ERROR");
            return;
        }

        std::cout << (db.persist(key) ? 1 : 0) << std::endl;
        logger.log("Expiration removed");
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