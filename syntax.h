#ifndef SYNTAX_H
#define SYNTAX_H

#include "token.h"
#include "tables.h"
#include <stack>

class Syntax{
private:
public:
    Syntax(){}

    treeNode* parse(std::vector<Token>& tokens){
        std::stack<int> stateStack;
        std::stack<treeNode*> nodeStack;

        stateStack.push(0);

        size_t index = 0;

        while(true){
            int state = stateStack.top();
            std::string tmp = (index < tokens.size()) ? tokens[index].tok_to_str() : "#";

            if(actionTable.find({state, tmp}) == actionTable.end()){
                std::cout << "В таблице action не найден переход " << state << ' ' << tmp << '\n';
                return nullptr;
            }

            std::pair<char, int> action = actionTable[{state, tmp}];

            if(action.first == 'S'){
                stateStack.push(action.second);
                nodeStack.push(new treeNode(tokens[index].lexeme));
                index++;
            } else if(action.first == 'R'){
                int pop_cnt = prod[action.second].first;
                std::string name = prod[action.second].second;

                if(nodeStack.size() < pop_cnt || stateStack.size() < pop_cnt){
                    std::cout << "er2\n";
                    return nullptr;
                }

                treeNode* node = new treeNode(name);
                if(pop_cnt > 0){
                    std::vector<treeNode*> children(pop_cnt);
                    for(int i = 0; i < pop_cnt; ++i){
                        children[pop_cnt - 1 - i] = nodeStack.top();
                        nodeStack.pop();
                        stateStack.pop();
                    }
                    for(int i = 0; i < pop_cnt; ++i){
                        node->addChild(children[i]);
                        children[i]->parent = node;
                    }
                    nodeStack.push(node);
                    if(gotoTable.find({stateStack.top(), name}) == gotoTable.end()){
                        std::cout << "er3\n";
                        return nullptr;
                    }
                    stateStack.push(gotoTable[{stateStack.top(), name}]);
                }
            } else if(action.first == 'A'){
                return nodeStack.top();
            } else {
                std::cout << "er4\n";
                return nullptr;
            }
        }
    }
};

#endif
