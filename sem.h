#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <iostream>
#include <vector>
#include <string>
#include "tables.h"
#include "hashtable.h"

class Semantic {
private:
    std::vector<std::string> errors;
    std::string postfixCode;
    std::string programName;
    bool hasError;
    
public:
    Semantic() : hasError(false) {}
    
    std::string analyze(treeNode* root, Htable& table) {
        errors.clear();
        postfixCode.clear();
        programName = "";
        hasError = false;
        
        checkProgram(root);
        
        if (root->children.size() > 1) {
            processDescriptions(root->children[1], table);
        }
        
        if (root->children.size() > 2) {
            processOperators(root->children[2], table);
        }
        
        if (hasError) {
            return getErrors();
        } else {
            return postfixCode;
        }
    }
    
    std::string getErrors() const {
        std::string result;
        for (const auto& error : errors) {
            result += error + "\n";
        }
        return result;
    }
    
    bool hasErrors() const {
        return hasError;
    }
    
private:
    void checkProgram(treeNode* programNode) {
        std::string beginName = getIdName(programNode->children[0]->children[1]);
        
        treeNode* endNode = programNode->children[3];
        std::string endName = getIdName(programNode->children[3]->children[1]);
        
        if (beginName != endName) {
            errors.push_back("Имена программы не совпадают: " + 
                           beginName + " != " + endName);
            hasError = true;
        }
        
        programName = beginName;
    }
    
    void processDescriptions(treeNode* descriptionsNode, Htable& table) {
        if (descriptionsNode->children.size() >= 1) {
            treeNode* descrNode = descriptionsNode->children[0];
            processDescr(descrNode, table);
            
            if (descriptionsNode->children.size() > 1) {
                processDescriptions(descriptionsNode->children[1], table);
            }
        }
    }
    
    void processDescr(treeNode* descrNode, Htable& table) {        
        treeNode* typeNode = descrNode->children[0];
        treeNode* varListNode = descrNode->children[1];
        
        std::string type = typeNode->children[0]->name;
        
        int varCount = processVarList(varListNode, type, table);
        
        std::string varNames = varListNames(varListNode);
        postfixCode += type + " " + varNames + " " + std::to_string(varCount + 1) + " DECL\n";
    }
    
    int processVarList(treeNode* varListNode, std::string& type, Htable& table) {
        int count = 0;
        
        if (varListNode->children.size() > 0) {
            treeNode* idNode = varListNode->children[0];
            std::string varName = getIdName(idNode);
            
            count = 1;
            
            if (varName == programName) {
                errors.push_back("Имя переменной совпадает с именем программы: " + varName);
                hasError = true;
            }
            
            if (table.get_cnt(varName) == 1) {
                errors.push_back("Повторное объявление переменной: " + varName);
                hasError = true;
            } else {
                table.set_cnt(varName);
                table.set_type(varName, type);
            }
            
            if (varListNode->children.size() > 2) {
                count += processVarList(varListNode->children[2], type, table);
            }
        }
        return count;
    }
    
    std::string varListNames(treeNode* varListNode) {
        std::string result;
        
        if (varListNode->children.size() > 0) {
            treeNode* idNode = varListNode->children[0];
            std::string name = getIdName(idNode);
            
            result = name;
            
            if (varListNode->children.size() > 1) {
                std::string restNames = varListNames(varListNode->children[2]);
                if (!restNames.empty()) {
                    result += " " + restNames;
                }
            }
        }
        
        return result;
    }
    
    void processOperators(treeNode* operatorsNode, Htable& table) {
        if (operatorsNode->children.size() >= 1) {
            treeNode* opNode = operatorsNode->children[0];
            processOp(opNode, table);
            
            if (operatorsNode->children.size() > 1) {
                processOperators(operatorsNode->children[1], table);
            }
        }
    }
    
    void processOp(treeNode* opNode, Htable& table) {
        treeNode* idNode = opNode->children[0];
        std::string varName = getIdName(idNode);
        
        if (table.get_cnt(varName) == 0) {
            errors.push_back("Необъявленная переменная: " + varName);
            hasError = true;
            return;
        }
        
        std::string varType = table.get_type(varName);
        std::string exprType;
        std::string exprPostfix;
        
        treeNode* exprNode = opNode->children[2];
        if (exprNode->name == "NumExpr") {
            auto res = processNumExpr(exprNode, table);
            exprType = res.first;
            exprPostfix = res.second;
        } else if (exprNode->name == "StringExpr") {
            auto res = processStringExpr(exprNode, table);
            exprType = res.first;
            exprPostfix = res.second;
        } else {
            errors.push_back("Неизвестный тип выражения");
            hasError = true;
            return;
        }
        
        if (varType != exprType) {
            errors.push_back("Несовпадение типов при присваивании переменной '" + 
                           varName + "': " + varType + " != " + exprType);
            hasError = true;
        }
        
        if (!hasError) {
            postfixCode += varName + " " + exprPostfix + " =\n";
        }
    }
    
    std::pair<std::string, std::string> processNumExpr(treeNode* numExprNode, Htable& table) {
        if (numExprNode->children.size() == 1) {
            return processSimpleNumExpr(numExprNode->children[0], table);
        } else if (numExprNode->children.size() == 3) {
            std::string op = numExprNode->children[1]->name;
            
            auto left = processSimpleNumExpr(numExprNode->children[0], table);
            auto right = processNumExpr(numExprNode->children[2], table);
            
            if (left.first != "INTEGER" || right.first != "INTEGER") {
                errors.push_back("Несовпадение типов в числовом выражении");
                hasError = true;
                return {"ERROR", ""};
            }
            
            std::string postfix = left.second + " " + right.second + " " + op;
            return {"INTEGER", postfix};
        }
        
        return {"ERROR", ""};
    }
    
    std::pair<std::string, std::string> processSimpleNumExpr(treeNode* simpleNode, Htable& table) {
        treeNode* child = simpleNode->children[0];
        
        if (child->name == "Id") {
            std::string varName = getIdName(child);
            
            if (table.get_cnt(varName) == 0) {
                errors.push_back("Необъявленная переменная в выражении: " + varName);
                hasError = true;
                return {"ERROR", ""};
            }
            
            std::string type = table.get_type(varName);
            if (type != "INTEGER") {
                errors.push_back("Переменная '" + varName + "' не числового типа");
                hasError = true;
                return {"ERROR", ""};
            }
            
            return {type, varName};
        }
        else if (child->name == "Const") {
            if (child->children.size() > 0) {
                std::string constValue = child->children[0]->name;
                return {"INTEGER", constValue};
            }
        }
        else if (child->name == "(") {
            if (simpleNode->children.size() >= 3) {
                return processNumExpr(simpleNode->children[1], table);
            }
        }
        
        return {"ERROR", ""};
    }
    
    std::pair<std::string, std::string> processStringExpr(treeNode* stringExprNode, Htable& table) {
        if (stringExprNode->children.size() == 1) {
            return processSimpleStringExpr(stringExprNode->children[0], table);
        } else if (stringExprNode->children.size() == 3) {
            auto left = processSimpleStringExpr(stringExprNode->children[0], table);
            auto right = processStringExpr(stringExprNode->children[2], table);
            
            if (left.first != "CHARACTER" || right.first != "CHARACTER") {
                errors.push_back("Несовпадение типов в строковом выражении");
                hasError = true;
                return {"ERROR", ""};
            }
            
            std::string postfix = left.second + " " + right.second + " +";
            return {"CHARACTER", postfix};
        }
        
        return {"ERROR", ""};
    }
    
    std::pair<std::string, std::string> processSimpleStringExpr(treeNode* simpleNode, Htable& table) {
        if (simpleNode->children.size() > 0) {
            treeNode* stringNode = simpleNode->children[0];
            return {"CHARACTER", stringNode->name};
        }
        
        return {"ERROR", ""};
    }
    
    std::string getIdName(treeNode* idNode) {
        if (idNode->children.size() > 0) {
            return idNode->children[0]->name;
        }
        return idNode->name;
    }
};

#endif