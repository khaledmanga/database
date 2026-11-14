#include "executor.hpp"

#include "bplustree/bplustree.hpp"
#include "storage/page.hpp"
#include "tree/operation.hpp"

#include <algorithm>
#include <iostream>

QueryResult executeCreateTable(const CreateTableStatement &statement, Catalog &catalog) {
  for (const TableSchema &table : catalog.tables) {
    if (table.table_name == statement.table_name) {
      return {};
    }
  }

  TableSchema table;
  table.table_name = statement.table_name;
  table.columns = statement.columns;
  table.root_page_id = allocatePage();

  BPlusTree root{};
  root.type = static_cast<u16>(BNodeType::LEAF);
  writePage(table.root_page_id, convertBPlusTreeToPage(root));

  catalog.tables.push_back(table);

  QueryResult result;
  result.affected_rows = 1;
  return result;
}

QueryResult executeInsert(const InsertStatement &statement, Catalog &catalog) {
  TableSchema *t = nullptr;

  for (TableSchema &table : catalog.tables) {
    if (table.table_name == statement.table_name) {
      t = &table;
      break;
    }
  }

  if (t == nullptr) {
    return {};
  }

  std::string key;
  std::vector<std::string> values(t->columns.size());

  for (size_t i = 0; i < statement.columns.size(); i++) {
    for (size_t j = 0; j < t->columns.size(); j++) {
      if (statement.columns[i] == t->columns[j].name) {
        values[j] = statement.values[i].value;

        if (j == 0) {
          key = values[j];
        }

        break;
      }
    }
  }

  std::string value;

  for (size_t i = 0; i < values.size(); i++) {
    if (i > 0) {
      value += ",";
    }

    value += values[i];
  }

  KV kv;
  kv.key.assign(key.begin(), key.end());
  kv.value.assign(value.begin(), value.end());

  insert(t->root_page_id, kv);

  QueryResult result;
  result.affected_rows = 1;

  return result;
}

QueryResult executeSelect(const SelectStatement &statement, const Catalog &catalog) {
  const TableSchema *t = nullptr;

  for (const TableSchema &table : catalog.tables) {
    if (table.table_name == statement.table_name) {
      t = &table;
      break;
    }
  }

  if (t == nullptr) {
    return {};
  }

  std::vector<u8> key(statement.condition.value.value.begin(),
                      statement.condition.value.value.end());

  std::optional<KV> kv = search(t->root_page_id, key);

  if (!kv.has_value()) {
    return {};
  }

  std::string value(kv->value.begin(), kv->value.end());

  std::vector<std::string> values;
  size_t start = 0;

  while (start <= value.size()) {
    size_t end = value.find(',', start);

    if (end == std::string::npos) {
      end = value.size();
    }

    values.push_back(value.substr(start, end - start));

    if (end == value.size()) {
      break;
    }

    start = end + 1;
  }

  QueryResult result;

  for (size_t i = 0; i < t->columns.size(); i++) {
    if (statement.columns.empty() || std::find(statement.columns.begin(), statement.columns.end(),
                                               t->columns[i].name) != statement.columns.end()) {

      result.columns.push_back(t->columns[i].name);

      Value v = values[i];

      if (std::holds_alternative<int>(t->columns[i].type)) {
        v = std::stoi(values[i]);
      } else if (std::holds_alternative<bool>(t->columns[i].type)) {
        v = values[i] == "true";
      }

      if (result.records.empty()) {
        result.records.push_back({});
      }

      result.records[0].values.push_back(v);
    }
  }

  return result;
}

QueryResult executeUpdate(const UpdateStatement &statement, const Catalog &catalog) {
  const TableSchema *t = nullptr;

  for (const TableSchema &table : catalog.tables) {
    if (table.table_name == statement.table_name) {
      t = &table;
      break;
    }
  }

  if (t == nullptr) {
    return {};
  }

  std::vector<u8> key(statement.condition.value.value.begin(),
                      statement.condition.value.value.end());

  std::optional<KV> kv = search(t->root_page_id, key);

  if (!kv.has_value()) {
    return {};
  }

  std::string value(kv->value.begin(), kv->value.end());

  std::vector<std::string> values;
  size_t start = 0;

  while (start <= value.size()) {
    size_t end = value.find(',', start);

    if (end == std::string::npos) {
      end = value.size();
    }

    values.push_back(value.substr(start, end - start));

    if (end == value.size()) {
      break;
    }

    start = end + 1;
  }

  for (size_t i = 0; i < statement.columns.size(); i++) {
    for (size_t j = 0; j < t->columns.size(); j++) {
      if (statement.columns[i] == t->columns[j].name) {
        values[j] = statement.values[i].value;
        break;
      }
    }
  }

  std::string updated_value;

  for (size_t i = 0; i < values.size(); i++) {
    if (i > 0) {
      updated_value += ",";
    }

    updated_value += values[i];
  }

  kv->value.assign(updated_value.begin(), updated_value.end());

  QueryResult result;

  if (update(t->root_page_id, *kv)) {
    result.affected_rows = 1;
  }

  return result;
}

QueryResult executeDelete(const DeleteStatement &statement, Catalog &catalog) {
  const TableSchema *t = nullptr;

  for (const TableSchema &table : catalog.tables) {
    if (table.table_name == statement.table_name) {
      t = &table;
      break;
    }
  }

  if (t == nullptr) {
    return {};
  }

  // Chưa thể implement xóa thật vì B+ Tree chưa có remove().
  return {};
}

QueryResult executeShowTables(const Catalog &catalog) {
  QueryResult result;
  result.columns.push_back("Table");

  for (const TableSchema &table : catalog.tables) {
    Record record;
    record.values.push_back(table.table_name);
    result.records.push_back(record);
  }

  return result;
}

QueryResult executeDescribeTable(const DescribeTableStatement &statement, const Catalog &catalog) {
  QueryResult result;
  result.columns = {"Column", "Type"};

  for (const TableSchema &table : catalog.tables) {
    if (table.table_name != statement.table_name) {
      continue;
    }

    for (const ColumnSchema &column : table.columns) {
      std::string type;
      if (std::holds_alternative<int>(column.type)) {
        type = "INT";
      } else if (std::holds_alternative<bool>(column.type)) {
        type = "BOOLEAN";
      } else {
        type = "TEXT";
      }

      Record record;
      record.values.push_back(column.name);
      record.values.push_back(type);
      result.records.push_back(record);
    }
    return result;
  }

  return {};
}

void printShowTablesResult(const QueryResult &result) {
  std::cout << "Table\n";
  for (const Record &record : result.records) {
    if (!record.values.empty()) {
      std::visit([](const auto &value) { std::cout << value; }, record.values[0]);
      std::cout << '\n';
    }
  }
}

void printDescribeTableResult(const QueryResult &result) {
  std::cout << "Column\tType\n";
  for (const Record &record : result.records) {
    for (size_t i = 0; i < record.values.size(); ++i) {
      if (i > 0) {
        std::cout << '\t';
      }
      std::visit([](const auto &value) { std::cout << value; }, record.values[i]);
    }
    std::cout << '\n';
  }
}

QueryResult executeStatement(const Statement &statement, Catalog &catalog) {
  if (std::holds_alternative<ShowTablesStatement>(statement)) {
    return executeShowTables(catalog);
  }

  if (const auto *describe = std::get_if<DescribeTableStatement>(&statement)) {
    return executeDescribeTable(*describe, catalog);
  }

  if (const auto *create = std::get_if<CreateTableStatement>(&statement)) {
    return executeCreateTable(*create, catalog);
  }

  if (const auto *insert = std::get_if<InsertStatement>(&statement)) {
    return executeInsert(*insert, catalog);
  }

  if (const auto *select = std::get_if<SelectStatement>(&statement)) {
    return executeSelect(*select, catalog);
  }

  if (const auto *update = std::get_if<UpdateStatement>(&statement)) {
    return executeUpdate(*update, catalog);
  }

  if (const auto *remove = std::get_if<DeleteStatement>(&statement)) {
    return executeDelete(*remove, catalog);
  }

  return {};
}