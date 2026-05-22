#ifndef TRUTH_TABLE_H
#define TRUTH_TABLE_H

#include <vector>
#include <string>
#include <map>
#include "ast.h"

struct TableRow {
    std::map<char, bool> values;
    bool result;
};

struct TruthTable {
    std::vector<char> variables;
    std::vector<TableRow> rows;
};

TruthTable generateTruthTable(ExprNode* root, const std::vector<char>& variables);

#endif
