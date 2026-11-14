#ifndef SQL_PARSER_HPP
#define SQL_PARSER_HPP

#include "ast.hpp"
#include "common.hpp"
#include <vector>

Statement parseIntoInsertStatement(const std::vector<SqlToken> &tokens);
Statement parseIntoUpdateStatement(const std::vector<SqlToken> &tokens);
Statement parseIntoDeleteStatement(const std::vector<SqlToken> &tokens);
Statement parseIntoSelectStatement(const std::vector<SqlToken> &tokens);
Statement parseIntoCreateTableStatement(const std::vector<SqlToken> &tokens);
Statement parseIntoShowTablesStatement(const std::vector<SqlToken> &tokens);
Statement parseIntoDescribeTableStatement(const std::vector<SqlToken> &tokens);
Statement parseIntoStatement(const std::vector<SqlToken> &tokens);

#endif
