#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum Tokentype {
    KW,
    OP,
    D,
    CONST_INT,
    CONST_STR,
    ID,
    ERROR
};

struct Token{
    std::string lexeme;
    Tokentype type;
    int cnt;
    std::string var_type;
    Token(std::string lexeme, Tokentype type): lexeme(lexeme), type(type) { 
        cnt = 0;
        var_type = "";
    }

    std::string tok_to_str(){
        if((lexeme == "PROGRAM" || lexeme == "END" || lexeme == "INTEGER" || lexeme == "CHARACTER") && type == Tokentype::KW){
            return lexeme;
        } else if(type == Tokentype::ID){
            return "id_name";
        } else if((lexeme == "+" || lexeme == "-" || lexeme == "=") && type == Tokentype::OP){
            return lexeme;
        } else if((lexeme == "(" || lexeme == ")" || lexeme == ",") && type == Tokentype::D){
            return lexeme;
        } else if(type == Tokentype::CONST_INT){
            return "int_num";
        } else if(type == Tokentype::CONST_STR){
            return "string_const";
        }
        return "";
    }
};

#endif