#include "sql/ast.hpp"
#include "sql/catalog.hpp"
#include "sql/common.hpp"
#include "sql/executor.hpp"
#include "sql/lexer.hpp"
#include "sql/parser.hpp"
#include "sql/semantic.hpp"
#include "storage/metadata.hpp"
#include <fstream>
#include <string>

class Database {
private:
  std::string filename;
  Catalog catalog;
  Metadata metadata;

public:
  Database(std::string &filename);
  QueryResult execute(std::string &sql);
};