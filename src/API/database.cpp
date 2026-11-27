#include "database.hpp"

#include "storage/page.hpp"

#include <filesystem>
#include <iostream>

Database::Database(std::string &filename) : filename(filename) {
  database_file = this->filename;

  if (!std::filesystem::exists(this->filename) || std::filesystem::file_size(this->filename) == 0) {
    metadata.catalog_page_id = 1;
    metadata.next_page_id = 2;
    metadata.catalog = catalog;
    writePage(0, convertMetadataToPage(metadata));
    writePage(metadata.catalog_page_id, convertCatalogToPage(catalog));
    return;
  }

  metadata = convertPageToMetadata(readPage(0));
  catalog = convertPageToCatalog(readPage(metadata.catalog_page_id));
  metadata.catalog = catalog;
}

QueryResult Database::execute(std::string &sql) {
  std::vector<SqlToken> tokens = parser(sql);
  if (tokens.empty()) {
    std::cerr << "SQL error: empty or unsupported statement.\n";
    return {};
  }

  Statement statement = parseIntoStatement(tokens);
  SemanticResult semantic = validateStatement(statement, catalog);
  if (!semantic.isValid()) {
    for (const std::string &error : semantic.errors) {
      std::cerr << error << '\n';
    }
    return {};
  }

  return executeStatement(statement, catalog);
}