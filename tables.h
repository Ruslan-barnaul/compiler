#ifndef TABLES_H
#define TABLES_H

#include <map>
#include <string>
#include <vector>

std::map<std::pair<int, std::string>, std::pair<char, int>> actionTable = {
    {{0, "PROGRAM"}, {'S', 3}},
    {{1, "#"}, {'A', 0}},
    {{2, "INTEGER"}, {'S', 7}},
    {{2, "CHARACTER"}, {'S', 8}},
    {{3, "id_name"}, {'S', 10}},
    {{4, "id_name"}, {'S', 10}},
    {{5, "INTEGER"}, {'S', 7}},
    {{5, "CHARACTER"}, {'S', 8}},
    {{5, "id_name"}, {'R', 4}}, // Descriptions -> Descr
    {{6, "id_name"}, {'S', 10}},
    {{7, "id_name"}, {'R', 9}}, // Type -> INTEGER
    {{8, "id_name"}, {'R', 10}}, // Type -> CHARACTER
    {{9, "INTEGER"}, {'R', 2}}, // Begin -> PROGRAM Id
    {{9, "CHARACTER"}, {'R', 2}}, // Begin -> PROGRAM Id
    {{10, "END"}, {'R', 24}}, // Id -> id_name
    {{10, "INTEGER"}, {'R', 24}}, // Id -> id_name
    {{10, "CHARACTER"}, {'R', 24}}, // Id -> id_name
    {{10, ","}, {'R', 24}}, // Id -> id_name
    {{10, "="}, {'R', 24}}, // Id -> id_name
    {{10, ")"}, {'R', 24}}, // Id -> id_namev
    {{10, "+"}, {'R', 24}}, // Id -> id_name
    {{10, "-"}, {'R', 24}}, // Id -> id_name
    {{10, "id_name"}, {'R', 24}}, // Id -> id_name
    {{10, "#"}, {'R', 24}}, // Id -> id_name
    {{11, "END"}, {'S', 18}},
    {{12, "END"}, {'R', 6}}, // Operators -> Op
    {{12, "id_name"}, {'S', 10}},
    {{13, "="}, {'S', 20}},
    {{14, "id_name"}, {'R', 5}}, // Descriptions -> Descr Descriptions
    {{15, "INTEGER"}, {'R', 8}}, // Descr -> Type VarList
    {{15, "CHARACTER"}, {'R', 8}}, // Descr -> Type VarList
    {{15, "id_name"}, {'R', 8}}, // Descr -> Type VarList
    {{16, "INTEGER"}, {'R', 11}}, // Varlist -> Id
    {{16, "CHARACTER"}, {'R', 11}}, // Varlist -> Id
    {{16, ","}, {'S', 21}},
    {{16, "id_name"}, {'R', 11}}, // Varlist -> Id
    {{17, "#"}, {'R', 1}}, // Program -> Begin Descriptions Operators End
    {{18, "id_name"}, {'S', 10}},
    {{19, "END"}, {'R', 7}}, // Operators -> Op Operators
    {{20, "("}, {'S', 29}},
    {{20, "string_const"}, {'S', 30}},
    {{20, "id_name"}, {'S', 10}},
    {{20, "int_num"}, {'S', 31}},
    {{21, "id_name"}, {'S', 10}},
    {{22, "#"}, {'R', 3}}, // End -> END Id
    {{23, "END"}, {'R', 13}}, // Op -> Id = NumExpr
    {{23, "id_name"}, {'R', 13}}, // Op -> Id = NumExpr
    {{24, "END"}, {'R', 14}}, // Op -> Id = StringExpr
    {{24, "id_name"}, {'R', 14}}, // Op -> Id = StringExpr
    {{25, "END"}, {'R', 18}}, // NumExpr -> SimpleNumExpr
    {{25, ")"}, {'R', 18}}, // NumExpr -> SimpleNumExpr
    {{25, "+"}, {'S', 33}},
    {{25, "-"}, {'S', 34}},
    {{25, "id_name"}, {'R', 18}}, // NumExpr -> SimpleNumExpr
    {{26, "END"}, {'R', 22}}, // StringExpr -> SimpleStringExpr
    {{26, "+"}, {'S', 35}},
    {{26, "id_name"}, {'R', 22}}, // StringExpr -> SimpleStringExpr
    {{27, "END"}, {'R', 15}}, // SimpleNumExpr -> Id
    {{27, ")"}, {'R', 15}}, // SimpleNumExpr -> Id
    {{27, "+"}, {'R', 15}}, // SimpleNumExpr -> Id
    {{27, "-"}, {'R', 15}}, // SimpleNumExpr -> Id
    {{27, "id_name"}, {'R', 15}}, // SimpleNumExpr -> Id
    {{28, "END"}, {'R', 16}}, // SimpleNumExpr -> Const
    {{28, ")"}, {'R', 16}}, // SimpleNumExpr -> Const
    {{28, "+"}, {'R', 16}}, // SimpleNumExpr -> Const
    {{28, "-"}, {'R', 16}}, // SimpleNumExpr -> Const
    {{28, "id_name"}, {'R', 16}}, // SimpleNumExpr -> Const
    {{29, "("}, {'S', 29}},
    {{29, "id_name"}, {'S', 10}},
    {{29, "int_num"}, {'S', 31}},
    {{30, "END"}, {'R', 21}}, //SipmleStringExpr -> string_const
    {{30, "+"}, {'R', 21}}, //SipmleStringExpr -> string_const
    {{30, "id_name"}, {'R', 21}}, //SipmleStringExpr -> string_const
    {{31, "END"}, {'R', 25}}, // Const -> int_num
    {{31, ")"}, {'R', 25}}, // Const -> int_num
    {{31, "+"}, {'R', 25}}, // Const -> int_num
    {{31, "-"}, {'R', 25}}, // Const -> int_num
    {{31, "id_name"}, {'R', 25}}, // Const -> int_num
    {{32, "INTEGER"}, {'R', 12}}, // VarList -> Id, VarList
    {{32, "CHARACTER"}, {'R', 12}}, // VarList -> Id, VarList
    {{32, "id_name"}, {'R', 12}}, // VarList -> Id, VarList
    {{33, "("}, {'S', 29}},
    {{33, "id_name"}, {'S', 10}},
    {{33, "int_num"}, {'S', 31}},
    {{34, "("}, {'S', 29}},
    {{34, "id_name"}, {'S', 10}},
    {{34, "int_num"}, {'S', 31}},
    {{35, "string_const"}, {'S', 30}},
    {{36, ")"}, {'S', 40}},
    {{37, "END"}, {'R', 19}}, // NumExpr -> SimpleNumExpr + NumExpr
    {{37, ")"}, {'R', 19}}, // NumExpr -> SimpleNumExpr + NumExpr
    {{37, "id_name"}, {'R', 19}}, // NumExpr -> SimpleNumExpr + NumExpr
    {{38, "END"}, {'R', 20}}, // NumExpr -> SimpleNumExpr - NumExpr
    {{38, ")"}, {'R', 20}}, // NumExpr -> SimpleNumExpr - NumExpr
    {{38, "id_name"}, {'R', 20}}, // NumExpr -> SimpleNumExpr - NumExpr
    {{39, "END"}, {'R', 23}}, // StringExpr -> SimpleStringExpr + StringExpr
    {{39, "id_name"}, {'R', 23}}, // StringExpr -> SimpleStringExpr + StringExpr
    {{40, "END"}, {'R', 17}}, // SimpleNumExpr ->(NumExpr)
    {{40, ")"}, {'R', 17}}, // SimpleNumExpr ->(NumExpr)
    {{40, "+"}, {'R', 17}}, // SimpleNumExpr ->(NumExpr)
    {{40, "-"}, {'R', 17}}, // SimpleNumExpr ->(NumExpr)
    {{40, "id_name"}, {'R', 17}} // SimpleNumExpr ->(NumExpr)
};

std::map<std::pair<int, std::string>, int> gotoTable = {
    {{0, "Program"}, 1},
    {{0, "Begin"}, 2},
    {{2, "Descriptions"}, 4},
    {{2, "Descr"}, 5},
    {{2, "Type"}, 6},
    {{3, "Id"}, 9},
    {{4, "Operators"}, 11},
    {{4, "Id"}, 13},
    {{4, "Op"}, 12},
    {{5, "Descriptions"}, 14},
    {{5, "Descr"}, 5},
    {{5, "Type"}, 6},
    {{6, "Id"}, 16},
    {{6, "VarList"}, 15},
    {{11, "End"}, 17},
    {{12, "Operators"}, 19},
    {{12, "Id"}, 13},
    {{12, "Op"}, 12},
    {{18, "Id"}, 22},
    {{20, "Id"}, 27},
    {{20, "NumExpr"}, 23},
    {{20, "StringExpr"}, 24},
    {{20, "SimpleNumExpr"}, 25},
    {{20, "Const"}, 28},
    {{20, "SimpleStringExpr"}, 26},
    {{21, "Id"}, 16},
    {{21, "VarList"}, 32},
    {{29, "Id"}, 27},
    {{29, "NumExpr"}, 36},
    {{29, "SimpleNumExpr"}, 25},
    {{29, "Const"}, 28},
    {{33, "Id"}, 27},
    {{33, "NumExpr"}, 37},
    {{33, "SimpleNumExpr"}, 25},
    {{33, "Const"}, 28},
    {{34, "Id"}, 27},
    {{34, "NumExpr"}, 38},
    {{34, "SimpleNumExpr"}, 25},
    {{34, "Const"}, 28},
    {{35, "StringExpr"}, 39},
    {{35, "SimpleStringExpr"}, 26}
};

std::map<int, std::pair<int, std::string>> prod = {
    {1, {4, "Program"}},
    {2, {2, "Begin"}},
    {3, {2, "End"}},
    {4, {1, "Descriptions"}},
    {5, {2, "Descriptions"}},
    {6, {1, "Operators"}},
    {7, {2, "Operators"}},
    {8, {2, "Descr"}},
    {9, {1, "Type"}},
    {10, {1, "Type"}},
    {11, {1, "VarList"}},
    {12, {3, "VarList"}},
    {13, {3, "Op"}},
    {14, {3, "Op"}},
    {15, {1, "SimpleNumExpr"}},
    {16, {1, "SimpleNumExpr"}},
    {17, {3, "SimpleNumExpr"}},
    {18, {1, "NumExpr"}},
    {19, {3, "NumExpr"}},
    {20, {3, "NumExpr"}},
    {21, {1, "SimpleStringExpr"}},
    {22, {1, "StringExpr"}},
    {23, {3, "StringExpr"}},
    {24, {1, "Id"}},
    {25, {1, "Const"}}
};

class treeNode{
public:
    std::string name;
    std::vector<treeNode*> children;
    treeNode* parent;

    treeNode(std::string n) : name(n), parent(nullptr) {}

    void addChild(treeNode* child){
        children.push_back(child);
    }
};

void printTree(treeNode* node, int depth, std::ofstream& out){
    for(int i = 0; i < depth; ++i){
        out << "  ";
    }
    out << node->name << '\n';
    for(int i = 0; i < node->children.size(); ++i){
        printTree(node->children[i], depth + 1, out);
    }
}

#endif