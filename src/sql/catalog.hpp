#ifndef SQL_CATALOG_HPP
#define SQL_CATALOG_HPP

#include "include/common.hpp"
#include <string>
#include <variant>
#include <vector>

using MultiType = std::variant<int, std::string, bool>;

struct ColumnSchema {
  std::string name;
  MultiType type;
};

struct TableSchema {
  std::string table_name;
  std::vector<ColumnSchema> columns;
  u8 root_page_id = 0;
};

struct Catalog {
  std::vector<TableSchema> tables;
};

Page convertCatalogToPage(const Catalog &catalog);
Catalog convertPageToCatalog(const Page &page);

#endif
