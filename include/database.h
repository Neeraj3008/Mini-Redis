#ifndef DATABASE_H
#define DATABASE_H

#include<string>
#include<unordered_map>
#include<chrono>
#include<vector>

class Database{
    private:
        std::unordered_map<std::string , std::string> data;
        std::unordered_map<std::string , std::chrono::steady_clock::time_point> expiry_mp;
    
    public:
        void set(const std::string& key , const std::string& value);

        std::string get(const std::string& key);

        bool del(const std::string& key);

        bool exists(const std::string& key);

        void append(const std::string& key, const std::string& value);
};
#endif