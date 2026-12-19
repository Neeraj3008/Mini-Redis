
#include <iostream>
#include <string>

#include "database.h"
#include "command_handler.h"
#include "logger.h"

int main() {
    Database db;
    CommandHandler handler(db);
    Logger logger;
    logger.log("Database initialised");

    std::string input;

    std::cout << "Welcome to Mini-Redis!" << std::endl;

    while (true) {
        std::cout << "redis> ";

        if (!std::getline(std::cin, input)) {
            break;
        }

        if (input == "EXIT") {
            handler.execute(input);
            break;
        }

        handler.execute(input);
    }

    return 0;
}
