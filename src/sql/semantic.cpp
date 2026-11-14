#include "semantic.hpp"

namespace {

const TableSchema *findTable(const Catalog &catalog, const std::string &name) {
  for (const TableSchema &table : catalog.tables) {
    if (table.table_name == name) {
      return &table;
    }
  }

  return nullptr;
}

const ColumnSchema *findColumn(const TableSchema &table, const std::string &name) {
  for (const ColumnSchema &column : table.columns) {
    if (column.name == name) {
      return &column;
    }
  }

  return nullptr;
}

bool matchesType(const MultiType &type, const Literal &value) {
  if (std::holds_alternative<int>(type)) {
    return value.type == Token::INTEGER_LITERAL;
  }

  if (std::holds_alternative<bool>(type)) {
    return value.type == Token::BOOLEAN_LITERAL;
  }

  return value.type == Token::STRING_LITERAL;
}

void validateColumnValue(const TableSchema &table, const std::string &column_name,
                         const Literal &value, SemanticResult &result) {
  const ColumnSchema *column = findColumn(table, column_name);

  if (column == nullptr) {
    result.errors.push_back("Column '" + column_name + "' does not exist in table '" +
                            table.table_name + "'.");

    return;
  }

  if (!matchesType(column->type, value)) {
    result.errors.push_back("Value for column '" + column_name +
                            "' does not match the column type.");
  }
}

void validateCondition(const TableSchema &table, const Condition &condition,
                       SemanticResult &result) {
  if (condition.key.empty()) {
    return;
  }

  validateColumnValue(table, condition.key, condition.value, result);
}

void validateSelectedColumns(const TableSchema &table, const std::vector<std::string> &columns,
                             SemanticResult &result) {
  for (const std::string &column : columns) {
    if (column == "*") {
      continue;
    }

    if (findColumn(table, column) == nullptr) {
      result.errors.push_back("Column '" + column + "' does not exist in table '" +
                              table.table_name + "'.");
    }
  }
}

} // namespace

SemanticResult validateStatement(const Statement &statement, const Catalog &catalog) {
  SemanticResult result;

  if (std::holds_alternative<DescribeTableStatement>(statement)) {
    const DescribeTableStatement &current = std::get<DescribeTableStatement>(statement);
    if (findTable(catalog, current.table_name) == nullptr) {
      result.errors.push_back("Table '" + current.table_name + "' does not exist.");
    }
  }

  /*
   * CREATE TABLE
   */
  else if (std::holds_alternative<CreateTableStatement>(statement)) {
    const CreateTableStatement &current = std::get<CreateTableStatement>(statement);

    if (findTable(catalog, current.table_name) != nullptr) {
      result.errors.push_back("Table '" + current.table_name + "' already exists.");
      return result;
    }

    for (const ColumnSchema &column : current.columns) {
      if (column.name.empty()) {
        result.errors.push_back("CREATE TABLE column name cannot be empty.");
      }
    }
  }

  /*
   * INSERT
   */
  else if (std::holds_alternative<InsertStatement>(statement)) {
    const InsertStatement &current = std::get<InsertStatement>(statement);

    const TableSchema *table = findTable(catalog, current.table_name);

    if (table == nullptr) {
      result.errors.push_back("Table '" + current.table_name + "' does not exist.");

      return result;
    }

    if (current.columns.size() != current.values.size()) {
      result.errors.push_back("INSERT column and value counts do not match.");
    }

    for (size_t i = 0; i < current.columns.size(); ++i) {
      validateColumnValue(*table, current.columns[i], current.values[i], result);
    }
  }

  /*
   * UPDATE
   */
  else if (std::holds_alternative<UpdateStatement>(statement)) {
    const UpdateStatement &current = std::get<UpdateStatement>(statement);

    const TableSchema *table = findTable(catalog, current.table_name);

    if (table == nullptr) {
      result.errors.push_back("Table '" + current.table_name + "' does not exist.");

      return result;
    }

    if (current.columns.size() != current.values.size()) {
      result.errors.push_back("UPDATE column and value counts do not match.");
    }

    for (size_t i = 0; i < current.columns.size(); ++i) {
      validateColumnValue(*table, current.columns[i], current.values[i], result);
    }

    validateCondition(*table, current.condition, result);
  }

  /*
   * DELETE
   */
  else if (std::holds_alternative<DeleteStatement>(statement)) {
    const DeleteStatement &current = std::get<DeleteStatement>(statement);

    const TableSchema *table = findTable(catalog, current.table_name);

    if (table == nullptr) {
      result.errors.push_back("Table '" + current.table_name + "' does not exist.");

      return result;
    }

    validateCondition(*table, current.condition, result);
  }

  /*
   * SELECT
   */
  else if (std::holds_alternative<SelectStatement>(statement)) {
    const SelectStatement &current = std::get<SelectStatement>(statement);

    const TableSchema *table = findTable(catalog, current.table_name);

    if (table == nullptr) {
      result.errors.push_back("Table '" + current.table_name + "' does not exist.");

      return result;
    }

    validateSelectedColumns(*table, current.columns, result);

    validateCondition(*table, current.condition, result);
  }

  return result;
}