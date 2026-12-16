#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include "database.h"
#include<string>

class CommandHandler{
    private:
        Database& db;

    public:
        CommandHandler(Database& database);
        
        void execute(const std::string& input);

};

#endif
