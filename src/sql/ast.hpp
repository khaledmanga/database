#ifndef SQL_AST_HPP
#define SQL_AST_HPP

#include "catalog.hpp"
#include "common.hpp"

#include <string>
#include <variant>
#include <vector>

struct Literal {
  Token type = Token::UNKNOWN;
  std::string value;
};

struct Condition {
  std::string key;
  Literal value;
};

struct InsertStatement {
  std::string table_name;
  std::vector<std::string> columns;
  std::vector<Literal> values;
};

struct UpdateStatement {
  std::string table_name;
  std::vector<std::string> columns;
  std::vector<Literal> values;
  Condition condition;
};

struct DeleteStatement {
  std::string table_name;
  Condition condition;
};

struct SelectStatement {
  std::string table_name;
  std::vector<std::string> columns;
  Condition condition;
};

struct CreateTableStatement {
  std::string table_name;
  std::vector<ColumnSchema> columns;
};

struct ShowTablesStatement {};

struct DescribeTableStatement {
  std::string table_name;
};

using Statement = std::variant<InsertStatement, UpdateStatement, DeleteStatement, SelectStatement,
                               CreateTableStatement, ShowTablesStatement, DescribeTableStatement>;

#endif
