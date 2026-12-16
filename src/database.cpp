#include "database.h"
#include<iostream>
#include<optional>
#include<algorithm>

void Database::set(const std::string& key , const std::string& value){
    data[key] = value;
    expiry_mp.erase(key);
}

std::string Database::get(const std::string& key){
    auto it= data.find(key);
    if(it != data.end()){
        return it->second;
    }
    else{
        return "";
    }
}

bool Database::del(const std::string& key){
    auto it  = data.find(key);
    if(it == data.end()){
        return false;
    } 
    else{
        data.erase(key);
        expiry_mp.erase(key);
        return true;
    }
}
bool Database::exists(const std::string& key){
    auto it  = data.find(key);
    if(it == data.end()){
        return false;
    } 
    else{
        return true;
    }

}
void Database::append(const std::string& key, const std::string& value){
    auto it  = data.find(key);
    if(it == data.end()){
        std::cout << "no such key" << std::endl;
    }
    else{
        std::string s = it->second + value;
        data[key] = s;

    }

}