#include "truth_table.h"
#include "evaluator.h"
#include <cmath>
#include <map>

void generateCombinations(const std::vector<char>& vars, 
                          size_t index, 
                          std::map<char, bool>& current,
                          std::vector<TableRow>& rows,
                          ExprNode* root) {
    if (index == vars.size()) {
        TableRow row;
        row.values = current;
        row.result = evaluate(root, current);
        rows.push_back(row);
        return;
    }
    
    current[vars[index]] = false;
    generateCombinations(vars, index + 1, current, rows, root);
    
    current[vars[index]] = true;
    generateCombinations(vars, index + 1, current, rows, root);
}

TruthTable generateTruthTable(ExprNode* root, const std::vector<char>& variables) {
    TruthTable table;
    table.variables = variables;
    
    std::map<char, bool> current;
    generateCombinations(variables, 0, current, table.rows, root);
    
    return table;
}
