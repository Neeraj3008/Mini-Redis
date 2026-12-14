#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <chrono>
using namespace std;
unordered_map<string,string> mp;
unordered_map<string,chrono::steady_clock::time_point> exp_mp;

void expiry(string &s,int n){
    auto current = chrono::steady_clock::now();
    auto expiration = current + chrono::seconds(n);
    exp_mp[s] = expiration;
}


int main() {
   
    while(true){
        string input;
        getline(cin,input);
        if(input == "exit"){
            break;
        }
        else{
            stringstream ss(input);
            string word;
            vector<string> dict;
            while(ss>>word){
                dict.push_back(word);
            }
            if(dict[0] == "SET"){
                mp[dict[1]] = dict[2];
                cout << "Inserted" << endl;
            }
            if(dict[0] == "GET"){
                if(mp.find(dict[1]) != mp.end() && chrono::steady_clock::now() <= exp_mp[dict[1]]){
                cout << mp[dict[1]] << endl;
                }
                else{
                    cout << "NULl" << endl; 
                }
            }
            if(dict[0] == "DEL"){
                mp.erase(dict[1]);
            }
            if(dict[0] == "EXISTS"){
                if(mp.find(dict[1]) != mp.end()){
                    cout << "yes" << endl;
                }
                else{
                    cout << "no" << endl;
                }
            }
            if(dict[0] == "KEYS"){
                for(auto it : mp){
                    cout << it.first << endl;
                }
            }
            if(dict[0] == "APPEND"){
                if(mp.find(dict[1]) == mp.end()){
                    cout << "NO entry" << endl;
                    continue;
                }
                auto it = mp.find(dict[1]);
                it->second = it->second+dict[2];
            }
            if(dict[0] == "INCR"){
                if(mp.find(dict[1]) == mp.end()){
                    cout << "NO entry" << endl;
                    continue;
                }
                auto it = mp.find(dict[1]);
                int n = stoi(it->second);
                n++;
                string s = to_string(n);
                it->second = s;
                
            }
            if(dict[0] == "DECR"){
                if(mp.find(dict[1]) == mp.end()){
                    cout << "NO entry" << endl;
                    continue;
                }
                auto it = mp.find(dict[1]);
                int n = stoi(it->second);
                n--;
                string s = to_string(n);
                it->second = s;
                
            }
            if(dict[0] == "STRLEN"){
                if(mp.find(dict[1]) == mp.end()){
                    cout << "NO entry" << endl;
                    continue;
                }
                auto it = mp.find(dict[1]);
                int n = it->second.size();
                cout << n << endl;
            }
            if(dict[0] == "MSET"){
                
                for(int i = 1;i<dict.size();i+=2){
                    mp[dict[i]] = dict[i+1];
                }
                cout << "INSERTED VALUES" << endl;
            }
            if(dict[0] == "MGET"){
                cout << "inside mget" << endl;
                for(int i = 1;i<dict.size();i++){
                    cout << mp[dict[i]] << endl;
                }
            }
            if(dict[0] == "EXPIRE"){
                expiry(dict[1],stoi(dict[2]));
            }
            
            
        }

    }
    


}