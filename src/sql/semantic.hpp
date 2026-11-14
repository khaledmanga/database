#ifndef SQL_SEMANTIC_HPP
#define SQL_SEMANTIC_HPP

#include "ast.hpp"
#include "catalog.hpp"

#include <string>
#include <vector>

struct SemanticResult {
  std::vector<std::string> errors;

  bool isValid() const { return errors.empty(); }
};

SemanticResult validateStatement(const Statement &statement, const Catalog &catalog);

#endif
