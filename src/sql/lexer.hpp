#ifndef SQL_LEXER_HPP
#define SQL_LEXER_HPP

#include "common.hpp"
#include <cctype>

std::vector<SqlToken> parseInsertSQL(const std::string &raw_sql);
std::vector<SqlToken> parseUpdateSQL(const std::string &raw_sql);
std::vector<SqlToken> parseDeleteSQL(const std::string &raw_sql);
std::vector<SqlToken> parseSelectSQL(const std::string &raw_sql);
std::vector<SqlToken> parseCreateTableSQL(const std::string &raw_sql);
std::vector<SqlToken> parseShowTablesSQL(const std::string &raw_sql);
std::vector<SqlToken> parseDescribeTableSQL(const std::string &raw_sql);
std::vector<SqlToken> parser(const std::string &raw_sql);

#endif
