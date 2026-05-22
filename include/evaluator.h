#ifndef EVALUATOR_H
#define EVALUATOR_H

#include <map>
#include "ast.h"

bool evaluate(ExprNode* node, const std::map<char, bool>& vars);

#endif
