#include "hash_table.h"
#include "token.h"

class lexer{
private:
    int state;
    std::string str;

    bool isalpha(char c) {return 'A' <= c && c <= 'Z' || 'a' <= c && c <= 'z';}
    bool isdigit(char c) {return '0' <= c && c <= '9';}
    bool isd(char c) {return c == '\n' || c == ' ' || c == '\t' || c == '\r' || c == ')' || c == '(' || c == ',' || c == '+' || c == '=' || c == '-';}

    void func1(int new_state, char ch, char c, Htable& table, std::ofstream& fout){
        if(ch == c){
            state = new_state;
            str += ch;
        } else if(isalpha(ch)){
            state = 30;
            str += ch;
        } else  if(isd(ch)){
            enter_to_file(str, Tokentype::ID, fout, table);
            table.insert(str, Tokentype::ID);
            str = "";
            state = 0;
            lex_func(ch, table, fout);
        } else {
            state = 31;
            str += ch;
        }
    }

public:
    lexer() : state(0), str(""){}

    void lex_func(char ch, Htable& table, std::ofstream& fout){
        if(state == 0){
            if(ch == '+' || ch == '-' || ch == '='){
                enter_to_file(str + ch, Tokentype::OP, fout, table);
                table.insert(str + ch, Tokentype::OP);
            } else if(ch == '(' || ch == ')' || ch == ','){
                enter_to_file(str + ch, Tokentype::D, fout, table);
                table.insert(str + ch, Tokentype::D);
            } else if(ch == '\''){
                state = 27;
                str += ch;
            } else if(ch == '0'){
                state = 28;
                str += ch;
            } else if(ch != 0 && isdigit(ch)){
                state = 29;
                str += ch;
            } else if(ch == 'P'){
                state = 1;
                str += ch;
            } else if(ch == 'E'){
                state = 8;
                str += ch;
            } else if(ch == 'I'){
                state = 11;
                str += ch;
            } else if(ch == 'C'){
                state = 18;
                str += ch;
            } else if(isalpha(ch)){
                state = 30;
                str += ch;
            } else if(isd(ch)){
                return;
            } else {
                state = 31;
                str += ch;
            }
        } else if(state == 1){
            func1(2, ch, 'R', table, fout);
        } else if(state == 2){
            func1(3, ch, 'O', table, fout);
        } else if(state == 3){
            func1(4, ch, 'G', table, fout);
        } else if(state == 4){
            func1(5, ch, 'R', table, fout);
        } else if(state == 5){
            func1(6, ch, 'A', table, fout);
        } else if(state == 6){
            func1(7, ch, 'M', table, fout);
        } else if(state == 7){
            if(isalpha(ch)){
                state = 30;
                str += ch;
            } else if(isd(ch)){
                enter_to_file(str, Tokentype::KW, fout, table);
                table.insert(str, Tokentype::KW);
                str = "";
                state = 0;
                lex_func(ch, table, fout);
            } else {
                state = 31;
                str += ch;
            }
        } else if(state == 8){
            func1(9, ch, 'N', table, fout);
        } else if(state == 9){
            func1(10, ch, 'D', table, fout);
        } else if(state == 10){
            if(isalpha(ch)){
                state = 30;
                str += ch;
            } else if(isd(ch)){
                enter_to_file(str, Tokentype::KW, fout, table);
                table.insert(str, Tokentype::KW);
                str = "";
                state = 0;
                lex_func(ch, table, fout);
            } else {
                state = 31;
                str += ch;
            }
        } else if(state == 11){
            func1(12, ch, 'N', table, fout);
        } else if(state == 12){
            func1(13, ch, 'T', table, fout);
        } else if(state == 13){
            func1(14, ch, 'E', table, fout);
        } else if(state == 14){
            func1(15, ch, 'G', table, fout);
        } else if(state == 15){
            func1(16, ch, 'E', table, fout);
        } else if(state == 16){
            func1(17, ch, 'R', table, fout);
        } else if(state == 17){
            if(isalpha(ch)){
                state = 30;
                str += ch;
            } else if(isd(ch)){
                enter_to_file(str, Tokentype::KW, fout, table);
                table.insert(str, Tokentype::KW);
                str = "";
                state = 0;
                lex_func(ch, table, fout);
            } else {
                state = 31;
                str += ch;
            }
        } else if(state == 18){
            func1(19, ch, 'H', table, fout);
        } else if(state == 19){
            func1(20, ch, 'A', table, fout);
        } else if(state == 20){
            func1(21, ch, 'R', table, fout);
        } else if(state == 21){
            func1(22, ch, 'A', table, fout);
        } else if(state == 22){
            func1(23, ch, 'C', table, fout);
        } else if(state == 23){
            func1(24, ch, 'T', table, fout);
        } else if(state == 24){
            func1(25, ch, 'E', table, fout);
        } else if(state == 25){
            func1(26, ch, 'R', table, fout);
        } else if(state == 26){
            if(isalpha(ch)){
                state = 30;
                str += ch;
            } else if(isd(ch)){
                enter_to_file(str, Tokentype::KW, fout, table);
                table.insert(str, Tokentype::KW);
                str = "";
                state = 0;
                lex_func(ch, table, fout);
            } else {
                state = 31;
                str += ch;
            }
        } else if(state == 27){
            if(ch == '\''){
                str += '\'';
                enter_to_file(str, Tokentype::CONST_STR, fout, table);
                table.insert(str, Tokentype::CONST_STR);
                str = "";
                state = 0;
            } else if(isalpha(ch) || isdigit(ch)){
                str += ch;
            } else if(isd(ch)){
                std::string s = "Incorrect string - ";
                enter_to_file(s + str, Tokentype::ERROR, fout, table);
                table.insert(s + str, Tokentype::ERROR);
                str = "";
                state = 0;
            } else {
                state = 31;
                str += ch;
            }
        } else if(state == 28){
            if(isd(ch)){
                enter_to_file(str, Tokentype::CONST_INT, fout, table);
                table.insert(str, Tokentype::CONST_INT);
                str = "";
                state = 0;
                lex_func(ch, table, fout);
            } else {
                state = 31;
                str += ch;
            }
        } else if(state == 29){
            if(isdigit(ch)){
                str += ch;
            } else if(isd(ch)){
                enter_to_file(str, Tokentype::CONST_INT, fout, table);
                table.insert(str, Tokentype::CONST_INT);
                str = "";
                state = 0;
                lex_func(ch, table, fout);
            } else {
                state = 31;
                str += ch;
            }
        } else if(state == 30){
            if(isalpha(ch)){
                str += ch;
            } else if(isd(ch)){
                enter_to_file(str, Tokentype::ID, fout, table);
                table.insert(str, Tokentype::ID);
                str = "";
                state = 0;
                lex_func(ch, table, fout);
            } else {
                state = 31;
                str += ch;
            }
        } else if(state == 31){
            if(isd(ch)){
                std::string s = "Incorrect string - ";
                enter_to_file(s + str, Tokentype::ERROR, fout, table);
                table.insert(s + str, Tokentype::ERROR);
                str = "";
                state = 0;
                lex_func(ch, table, fout);
            } else {
                str += ch;
            }
        }
    }
};