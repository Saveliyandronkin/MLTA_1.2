#ifndef VARIABLE_EXTRACTOR_H
#define VARIABLE_EXTRACTOR_H

#include <vector>
#include "ast.h"

std::vector<char> extractVariables(ExprNode* root);

#endif
