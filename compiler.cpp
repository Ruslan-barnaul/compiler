#include "hash_table.h"
#include "token.h"
#include "lexer.h"
#include "syntax.h"
#include "tables.h"
#include "sem.h"
int main(){
    setlocale(LC_ALL, "RU");

    std::ifstream in("in.txt");
    std::ofstream out("out.txt");

    lexer lex;
    Syntax syn;
    Htable table;
    std::vector<Token> tokens;

    char c;
    while(in.get(c)){
        lex.lex_func(c, table, out);
    }
    in.close();
    out.close();
    in.open("out.txt");
    out.open("out1.txt");
    std::string str1, str2, str3;
    while(in >> str1 >> str2 >> str3){
        if(str1 == "ERROR"){
            throw std::invalid_argument("ошибка в лексическом анализе");
        }        
        Token tok(str2, s_to_t(str1));
        tokens.push_back(tok);
    }
    treeNode* tree = syn.parse(tokens);
    if(tree){
        printTree(tree, 0, out);
    }
    in.close();
    out.close();
    in.open("out.txt");
    out.open("out2.txt");
    if(!tree){
        throw std::invalid_argument("ошибка в синтаксическом анализе");
    }
    Semantic sem;
    
    std::string result = sem.analyze(tree, table);
    
    if (sem.hasErrors()) {
        out << "Обнаружены ошибки:\n" << result << '\n';
    } else {
        out << "Постфиксная запись программы:\n" << result << '\n';
    }
    in.close();
    out.close();
}