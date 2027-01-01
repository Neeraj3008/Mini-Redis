#include "database.h"
#include<iostream>
#include <chrono>

bool Database::remove_if_expired(const std::string& key){
    auto expiry = expiry_mp.find(key);
    if(expiry == expiry_mp.end()){
        return false;
    }

    if(std::chrono::steady_clock::now() < expiry->second){
        return false;
    }

    data.erase(key);
    expiry_mp.erase(expiry);
    return true;
}

void Database::set(const std::string& key , const std::string& value){
    data[key] = value;
    expiry_mp.erase(key);
}

std::string Database::get(const std::string& key){
    if(remove_if_expired(key)){
        return "";
    }

    auto it= data.find(key);
    if(it != data.end()){
        return it->second;
    }
    else{
        return "";
    }
}

bool Database::del(const std::string& key){
    remove_if_expired(key);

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
    if(remove_if_expired(key)){
        return false;
    }

    auto it  = data.find(key);
    if(it == data.end()){
        return false;
    } 
    else{
        return true;
    }

}
void Database::append(const std::string& key, const std::string& value){
    if(remove_if_expired(key)){
        std::cout << "no such key" << std::endl;
        return;
    }

    auto it  = data.find(key);
    if(it == data.end()){
        std::cout << "no such key" << std::endl;
    }
    else{
        std::string s = it->second + value;
        data[key] = s;

    }

}
void Database::expire(const std::string& key , const int& time){
    if(data.find(key) == data.end()){
        std::cout << "NO such Key" << std::endl;
        return;
    }

    if(time <= 0){
        data.erase(key);
        expiry_mp.erase(key);
        return;
    }

    auto now = std::chrono::steady_clock::now();
    auto end = now + std::chrono::seconds(time);

    expiry_mp[key] = end;
    
}

int Database::ttl(const std::string& key){
    if(remove_if_expired(key)){
        return -2;
    }

    if(data.find(key) == data.end()){
        return -2;
    }

    auto expiry = expiry_mp.find(key);
    if(expiry == expiry_mp.end()){
        return -1;
    }

    auto remaining = expiry->second - std::chrono::steady_clock::now();
    if(remaining <= std::chrono::steady_clock::duration::zero()){
        remove_if_expired(key);
        return -2;
    }

    return static_cast<int>(std::chrono::duration_cast<std::chrono::seconds>(remaining).count());
}

bool Database::persist(const std::string& key){
    if(remove_if_expired(key) || data.find(key) == data.end()){
        return false;
    }

    return expiry_mp.erase(key) > 0;
}