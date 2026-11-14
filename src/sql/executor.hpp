
#ifndef SQL_EXECUTOR_HPP
#define SQL_EXECUTOR_HPP

#include "sql/ast.hpp"
#include "sql/catalog.hpp"

#include <string>
#include <variant>
#include <vector>

using Value = std::variant<int, std::string, bool>;

struct Record {
  std::vector<Value> values;
};

struct QueryResult {
  std::vector<std::string> columns;
  std::vector<Record> records;
  u64 affected_rows = 0;
};

QueryResult executeCreateTable(const CreateTableStatement &statement, Catalog &catalog);

QueryResult executeInsert(const InsertStatement &statement, Catalog &catalog);

QueryResult executeSelect(const SelectStatement &statement, const Catalog &catalog);

QueryResult executeUpdate(const UpdateStatement &statement, const Catalog &catalog);

QueryResult executeDelete(const DeleteStatement &statement, Catalog &catalog);

QueryResult executeShowTables(const Catalog &catalog);

QueryResult executeDescribeTable(const DescribeTableStatement &statement, const Catalog &catalog);

QueryResult executeStatement(const Statement &statement, Catalog &catalog);

void printShowTablesResult(const QueryResult &result);

void printDescribeTableResult(const QueryResult &result);

#endif
