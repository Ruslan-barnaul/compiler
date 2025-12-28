#ifndef HTABLE_H
#define HTABLE_H

#include <iostream>
#include <fstream>
#include "token.h"

std::string t_to_s(Tokentype tt){
    if(tt == Tokentype::KW){
        return "KW";
    } else if(tt == Tokentype::OP){
        return "OP";
    } else if(tt == Tokentype::D){
        return "D";
    } else if(tt == Tokentype::CONST_INT){
        return "CONST_INT";
    } else if(tt == Tokentype::ID){
        return "ID";
    } else if(tt == Tokentype::CONST_STR){
        return "CONST_STR";
    } else {
        return "ERROR";
    }
}

Tokentype s_to_t(std::string s){
    if(s == "KW"){
        return Tokentype::KW;
    } else if(s == "OP"){
        return Tokentype::OP;
    } else if(s == "D"){
        return Tokentype::D;
    } else if(s == "CONST_INT"){
        return Tokentype::CONST_INT;
    } else if(s == "ID"){
        return Tokentype::ID;
    } else if(s == "CONST_STR"){
        return Tokentype::CONST_STR;
    } else {
        return Tokentype::ERROR;
    }
}

class Htable{
private:
    size_t size = 100003;
    Token** table;

    friend void enter_to_file(std::string str, Tokentype type, std::ofstream& fout, Htable& table);

    int hash(const std::string str) const{
        long long num = 31;
        long long h = 0;
        for(int i = 0; i < str.size(); ++i){
            h += (num * str[i]) % size;
            h %= size;
            num = num * 31 % size;
        }
        return h;
    }

public:
    Htable(){
        table = new Token*[size];
        for(int i = 0; i < size; ++i){
            table[i] = nullptr;
        }
    }

    ~Htable(){
        for(int i = 0; i < size; ++i){
            delete table[i];
        }
        delete[] table;
    }

    void insert(std::string str, Tokentype type){
        if(type == Tokentype::ERROR){
            return;
        }
        int h = hash(str);
        for(int i = 0; i < size; ++i){
            long long index = (h + i * i) % size;

            if(table[index] == nullptr){
                table[index] = new Token(str, type);
                return;
            } else if(table[index]->lexeme == str){
                return;
            }
        }
    }

    int get_cnt(std::string& var){
        long long index = hash(var);
        for(int i = 0; i < size; ++i){
            if(table[index]->lexeme == var){
                return table[index]->cnt;
            }
        }
        return -1;
    }

    std::string get_type(std::string& var){
        long long index = hash(var);
        for(int i = 0; i < size; ++i){
            if(table[index]->lexeme == var){
                return table[index]->var_type;
            }
        }
        return "";
    }

    void set_cnt(std::string& var){
        long long index = hash(var);
        for(int i = 0; i < size; ++i){
            if(table[index]->lexeme == var){
                table[index]->cnt = 1;
            }
        }
    }

    void set_type(std::string& var, std::string& type1){
        long long index = hash(var);
        for(int i = 0; i < size; ++i){
            if(table[index]->lexeme == var){
                table[index]->var_type = type1;
            }
        }
    }
};

void enter_to_file(std::string str, Tokentype type, std::ofstream& fout, Htable& H){
    if(type == Tokentype::ERROR){
        fout << t_to_s(type) << ' ' << str << '\n';
        return;
    }
    int h = H.hash(str);
    for(int i = 0; i < H.size; ++i){
        long long index = (h + i * i) % H.size;

        if(H.table[index] == nullptr){
            fout << t_to_s(type) << ' ' << str << ' ' << index << '\n';
            return;
        } else if(H.table[index]->lexeme == str){
            fout << t_to_s(type) << ' ' << str << ' ' << index << '\n';
            return;
        }
    }
}

#endif