#include "catalog.hpp"
#include <cstring>

Page convertCatalogToPage(const Catalog &catalog) {
  Page page(PAGE_SIZE, 0);

  size_t offset = 0;

  u8 table_count = catalog.tables.size();

  std::memcpy(&page[offset], &table_count, sizeof(table_count));
  offset += sizeof(table_count);

  for (const auto &table : catalog.tables) {

    u8 table_name_size = table.table_name.size();

    std::memcpy(&page[offset], &table_name_size, sizeof(table_name_size));
    offset += sizeof(table_name_size);

    std::memcpy(&page[offset], table.table_name.data(), table_name_size);
    offset += table_name_size;

    std::memcpy(&page[offset], &table.root_page_id, sizeof(table.root_page_id));
    offset += sizeof(table.root_page_id);

    u8 column_count = table.columns.size();

    std::memcpy(&page[offset], &column_count, sizeof(column_count));
    offset += sizeof(column_count);

    for (const auto &column : table.columns) {
      u8 column_name_size = column.name.size();

      std::memcpy(&page[offset], &column_name_size, sizeof(column_name_size));
      offset += sizeof(column_name_size);

      std::memcpy(&page[offset], column.name.data(), column_name_size);
      offset += column_name_size;

      u8 type = column.type.index();

      std::memcpy(&page[offset], &type, sizeof(type));
      offset += sizeof(type);

      if (std::holds_alternative<int>(column.type)) {
        int value = std::get<int>(column.type);

        std::memcpy(&page[offset], &value, sizeof(value));
        offset += sizeof(value);

      } else if (std::holds_alternative<std::string>(column.type)) {
        const std::string &value = std::get<std::string>(column.type);

        u8 value_size = value.size();

        std::memcpy(&page[offset], &value_size, sizeof(value_size));
        offset += sizeof(value_size);

        std::memcpy(&page[offset], value.data(), value_size);
        offset += value_size;

      } else if (std::holds_alternative<bool>(column.type)) {
        bool value = std::get<bool>(column.type);

        std::memcpy(&page[offset], &value, sizeof(value));
        offset += sizeof(value);
      }
    }
  }

  return page;
}

Catalog convertPageToCatalog(const Page &page) {
  Catalog catalog;

  size_t offset = 0;

  u8 table_count;

  std::memcpy(&table_count, &page[offset], sizeof(table_count));
  offset += sizeof(table_count);

  for (u8 i = 0; i < table_count; ++i) {
    TableSchema table;
    u8 table_name_size;

    std::memcpy(&table_name_size, &page[offset], sizeof(table_name_size));
    offset += sizeof(table_name_size);

    table.table_name.assign(page.begin() + offset, page.begin() + offset + table_name_size);
    offset += table_name_size;

    std::memcpy(&table.root_page_id, &page[offset], sizeof(table.root_page_id));
    offset += sizeof(table.root_page_id);

    u8 column_count;

    std::memcpy(&column_count, &page[offset], sizeof(column_count));
    offset += sizeof(column_count);

    for (u8 j = 0; j < column_count; ++j) {
      ColumnSchema column;

      u8 column_name_size;

      std::memcpy(&column_name_size, &page[offset], sizeof(column_name_size));
      offset += sizeof(column_name_size);

      column.name.assign(page.begin() + offset, page.begin() + offset + column_name_size);
      offset += column_name_size;

      u8 type;

      std::memcpy(&type, &page[offset], sizeof(type));
      offset += sizeof(type);

      if (type == 0) {
        int value;

        std::memcpy(&value, &page[offset], sizeof(value));
        offset += sizeof(value);

        column.type = value;

      } else if (type == 1) {
        u8 value_size;

        std::memcpy(&value_size, &page[offset], sizeof(value_size));
        offset += sizeof(value_size);

        std::string value(page.begin() + offset, page.begin() + offset + value_size);
        offset += value_size;

        column.type = value;

      } else if (type == 2) {
        bool value;

        std::memcpy(&value, &page[offset], sizeof(value));
        offset += sizeof(value);

        column.type = value;
      }

      table.columns.push_back(column);
    }

    catalog.tables.push_back(table);
  }

  return catalog;
}