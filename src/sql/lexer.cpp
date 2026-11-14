#include "lexer.hpp"

/**
 * INSERT INTO table_name (column1, column2, ...) VALUES (value1, value2, ...);
 *
 * SELECT * FROM table_name;
 *
 * SELECT column1, column2, ... FROM table_name;
 *
 * UPDATE table_name SET column1 = value1, column2 = value2 WHERE condition;
 *
 * DELETE FROM table_name WHERE condition;
 *
 * SHOW TABLE;
 *
 * DESCRIBE TABLE table_name;
 */

std::vector<SqlToken> parseInsertSQL(const std::string &raw_sql) {
  std::vector<SqlToken> result;

  size_t offset = 0;

  while (offset < raw_sql.size()) {
    if (std::isspace(static_cast<unsigned char>(raw_sql[offset]))) {
      ++offset;
      continue;
    }

    if (!result.empty() && result.back().token == Token::INTO) {

      result.push_back({Token::IDENTIFIER, std::string(1, raw_sql[offset++])});

    } else if (result.size() >= 2 && result[result.size() - 2].token == Token::IDENTIFIER) {

      result.push_back({Token::IDENTIFIER, std::string(1, raw_sql[offset++])});

    } else if (!result.empty() && result.back().token == Token::VALUES) {

      if (std::isdigit(static_cast<unsigned char>(raw_sql[offset]))) {
        result.push_back({Token::INTEGER_LITERAL, std::string(1, raw_sql[offset++])});
      } else if (raw_sql.compare(offset, 4, "true") == 0 ||
                 raw_sql.compare(offset, 5, "false") == 0) {

        size_t length = raw_sql.compare(offset, 4, "true") == 0 ? 4 : 5;

        result.push_back({Token::BOOLEAN_LITERAL, raw_sql.substr(offset, length)});

        offset += length;

      } else {
        result.push_back({Token::STRING_LITERAL, std::string(1, raw_sql[offset++])});
      }

    } else if (raw_sql.compare(offset, 6, "INSERT") == 0) {
      result.push_back({Token::INSERT, "INSERT"});
      offset += 6;

    } else if (raw_sql.compare(offset, 4, "INTO") == 0) {
      result.push_back({Token::INTO, "INTO"});
      offset += 4;

    } else if (raw_sql.compare(offset, 6, "VALUES") == 0) {
      result.push_back({Token::VALUES, "VALUES"});
      offset += 6;

    } else if (raw_sql[offset] == '(') {
      result.push_back({Token::LEFT_PAREN, "("});
      offset++;

    } else if (raw_sql[offset] == ')') {
      result.push_back({Token::RIGHT_PAREN, ")"});
      offset++;

    } else if (raw_sql[offset] == ',') {
      result.push_back({Token::COMMA, ","});
      offset++;

    } else if (raw_sql[offset] == ';') {
      result.push_back({Token::SEMICOLON, ";"});
      offset++;

    } else {
      ++offset;
    }
  }

  return result;
}

std::vector<SqlToken> parseUpdateSQL(const std::string &raw_sql) {
  std::vector<SqlToken> result;

  size_t offset = 0;

  while (offset < raw_sql.size()) {
    if (std::isspace(static_cast<unsigned char>(raw_sql[offset]))) {
      ++offset;
      continue;
    }

    if (raw_sql.compare(offset, 6, "UPDATE") == 0) {
      result.push_back({Token::UPDATE, "UPDATE"});
      offset += 6;

    } else if (raw_sql.compare(offset, 3, "SET") == 0) {
      result.push_back({Token::SET, "SET"});
      offset += 3;

    } else if (raw_sql.compare(offset, 5, "WHERE") == 0) {
      result.push_back({Token::WHERE, "WHERE"});
      offset += 5;

    } else if (raw_sql[offset] == '=') {
      result.push_back({Token::EQUAL, "="});
      offset++;

    } else if (raw_sql[offset] == ',') {
      result.push_back({Token::COMMA, ","});
      offset++;

    } else if (raw_sql[offset] == ';') {
      result.push_back({Token::SEMICOLON, ";"});
      offset++;

    } else if (std::isdigit(static_cast<unsigned char>(raw_sql[offset]))) {
      result.push_back({Token::INTEGER_LITERAL, std::string(1, raw_sql[offset++])});

    } else if (raw_sql.compare(offset, 4, "true") == 0 ||
               raw_sql.compare(offset, 5, "false") == 0) {

      size_t length = raw_sql.compare(offset, 4, "true") == 0 ? 4 : 5;

      result.push_back({Token::BOOLEAN_LITERAL, raw_sql.substr(offset, length)});

      offset += length;

    } else if (raw_sql[offset] == '\'') {
      size_t start = ++offset;

      while (offset < raw_sql.size() && raw_sql[offset] != '\'') {
        offset++;
      }

      result.push_back({Token::STRING_LITERAL, raw_sql.substr(start, offset - start)});

      if (offset < raw_sql.size()) {
        offset++;
      }

    } else {
      result.push_back({Token::IDENTIFIER, std::string(1, raw_sql[offset++])});
    }
  }

  return result;
}

std::vector<SqlToken> parseDeleteSQL(const std::string &raw_sql) {
  std::vector<SqlToken> result;

  size_t offset = 0;

  while (offset < raw_sql.size()) {
    if (std::isspace(static_cast<unsigned char>(raw_sql[offset]))) {
      ++offset;
      continue;
    }

    if (raw_sql.compare(offset, 6, "DELETE") == 0) {
      result.push_back({Token::DELETE, "DELETE"});
      offset += 6;

    } else if (raw_sql.compare(offset, 4, "FROM") == 0) {
      result.push_back({Token::FROM, "FROM"});
      offset += 4;

    } else if (raw_sql.compare(offset, 5, "WHERE") == 0) {
      result.push_back({Token::WHERE, "WHERE"});
      offset += 5;

    } else if (raw_sql[offset] == '=') {
      result.push_back({Token::EQUAL, "="});
      offset++;

    } else if (raw_sql[offset] == ';') {
      result.push_back({Token::SEMICOLON, ";"});
      offset++;

    } else if (std::isdigit(static_cast<unsigned char>(raw_sql[offset]))) {
      result.push_back({Token::INTEGER_LITERAL, std::string(1, raw_sql[offset++])});

    } else {
      result.push_back({Token::IDENTIFIER, std::string(1, raw_sql[offset++])});
    }
  }

  return result;
}

std::vector<SqlToken> parseSelectSQL(const std::string &raw_sql) {
  std::vector<SqlToken> result;

  size_t offset = 0;

  while (offset < raw_sql.size()) {
    if (std::isspace(static_cast<unsigned char>(raw_sql[offset]))) {
      ++offset;
      continue;
    }

    if (raw_sql[offset] == '*') {
      result.push_back({Token::STAR, "*"});
      offset++;

    } else if (raw_sql.compare(offset, 6, "SELECT") == 0) {
      result.push_back({Token::SELECT, "SELECT"});
      offset += 6;

    } else if (raw_sql.compare(offset, 4, "FROM") == 0) {
      result.push_back({Token::FROM, "FROM"});
      offset += 4;

    } else if (raw_sql[offset] == ',') {
      result.push_back({Token::COMMA, ","});
      offset++;

    } else if (raw_sql[offset] == ';') {
      result.push_back({Token::SEMICOLON, ";"});
      offset++;

    } else {
      result.push_back({Token::IDENTIFIER, std::string(1, raw_sql[offset++])});
    }
  }

  return result;
}

std::vector<SqlToken> parseCreateTableSQL(const std::string &raw_sql) {
  std::vector<SqlToken> result;
  size_t offset = 0;

  while (offset < raw_sql.size()) {
    if (std::isspace(static_cast<unsigned char>(raw_sql[offset]))) {
      ++offset;
      continue;
    }

    if (raw_sql[offset] == '(') {
      result.push_back({Token::LEFT_PAREN, "("});
      ++offset;
    } else if (raw_sql[offset] == ')') {
      result.push_back({Token::RIGHT_PAREN, ")"});
      ++offset;
    } else if (raw_sql[offset] == ',') {
      result.push_back({Token::COMMA, ","});
      ++offset;
    } else if (raw_sql[offset] == ';') {
      result.push_back({Token::SEMICOLON, ";"});
      ++offset;
    } else {
      size_t start = offset;

      while (offset < raw_sql.size() && !std::isspace(static_cast<unsigned char>(raw_sql[offset])) &&
             raw_sql[offset] != '(' && raw_sql[offset] != ')' && raw_sql[offset] != ',' &&
             raw_sql[offset] != ';') {
        ++offset;
      }

      std::string word = raw_sql.substr(start, offset - start);
      if (word == "CREATE") {
        result.push_back({Token::CREATE, word});
      } else if (word == "TABLE") {
        result.push_back({Token::TABLE, word});
      } else if (word == "INT") {
        result.push_back({Token::TYPE_INT, word});
      } else if (word == "BIGINT") {
        result.push_back({Token::TYPE_BIGINT, word});
      } else if (word == "FLOAT") {
        result.push_back({Token::TYPE_FLOAT, word});
      } else if (word == "DOUBLE") {
        result.push_back({Token::TYPE_DOUBLE, word});
      } else if (word == "VARCHAR") {
        result.push_back({Token::TYPE_VARCHAR, word});
      } else if (word == "TEXT") {
        result.push_back({Token::TYPE_TEXT, word});
      } else if (word == "BOOLEAN") {
        result.push_back({Token::TYPE_BOOLEAN, word});
      } else if (word == "BLOB") {
        result.push_back({Token::TYPE_BLOB, word});
      } else if (word == "PRIMARY") {
        result.push_back({Token::PRIMARY, word});
      } else if (word == "KEY") {
        result.push_back({Token::KEY, word});
      } else if (word == "NOT") {
        result.push_back({Token::NOT, word});
      } else if (word == "NULL") {
        result.push_back({Token::NULL_KEYWORD, word});
      } else if (word == "UNIQUE") {
        result.push_back({Token::UNIQUE, word});
      } else if (word == "DEFAULT") {
        result.push_back({Token::DEFAULT, word});
      } else {
        result.push_back({Token::IDENTIFIER, word});
      }
    }
  }

  return result;
}

std::vector<SqlToken> parseShowTablesSQL(const std::string &raw_sql) {
  std::vector<SqlToken> result;
  size_t offset = 0;

  while (offset < raw_sql.size()) {
    if (std::isspace(static_cast<unsigned char>(raw_sql[offset]))) {
      ++offset;
      continue;
    }

    if (raw_sql[offset] == ';') {
      result.push_back({Token::SEMICOLON, ";"});
      ++offset;
      continue;
    }

    if (raw_sql.compare(offset, 4, "SHOW") == 0) {
      result.push_back({Token::SHOW, "SHOW"});
      offset += 4;

    } else if (raw_sql.compare(offset, 6, "TABLES") == 0) {
      result.push_back({Token::TABLE, "TABLES"});
      offset += 6;

    } else if (raw_sql.compare(offset, 5, "TABLE") == 0) {
      result.push_back({Token::TABLE, "TABLE"});
      offset += 5;

    } else {
      result.push_back({Token::IDENTIFIER, std::string(1, raw_sql[offset++])});
    }
  }

  return result;
}

std::vector<SqlToken> parseDescribeTableSQL(const std::string &raw_sql) {
  std::vector<SqlToken> result;
  size_t offset = 0;

  while (offset < raw_sql.size()) {
    if (std::isspace(static_cast<unsigned char>(raw_sql[offset]))) {
      ++offset;
      continue;
    }

    if (raw_sql.compare(offset, 8, "DESCRIBE") == 0) {
      result.push_back({Token::DESCRIBE, "DESCRIBE"});
      offset += 8;

    } else if (raw_sql.compare(offset, 5, "TABLE") == 0) {
      result.push_back({Token::TABLE, "TABLE"});
      offset += 5;

    } else if (raw_sql[offset] == ';') {
      result.push_back({Token::SEMICOLON, ";"});
      ++offset;

    } else {
      const size_t start = offset;
      while (offset < raw_sql.size() &&
             !std::isspace(static_cast<unsigned char>(raw_sql[offset])) &&
             raw_sql[offset] != ';') {
        ++offset;
      }

      result.push_back({Token::IDENTIFIER, raw_sql.substr(start, offset - start)});
    }
  }

  return result;
}

std::vector<SqlToken> parser(const std::string &raw_sql) {
  size_t offset = 0;
  while (offset < raw_sql.size() && std::isspace(static_cast<unsigned char>(raw_sql[offset]))) {
    ++offset;
  }

  const std::string statement = raw_sql.substr(offset);

  if (statement.compare(0, 4, "SHOW") == 0)
    return parseShowTablesSQL(statement);

  else if (statement.compare(0, 8, "DESCRIBE") == 0)
    return parseDescribeTableSQL(statement);

  else if (statement.compare(0, 6, "INSERT") == 0)
    return parseInsertSQL(statement);

  else if (statement.compare(0, 6, "SELECT") == 0)
    return parseSelectSQL(statement);

  else if (statement.compare(0, 6, "UPDATE") == 0)
    return parseUpdateSQL(statement);

  else if (statement.compare(0, 6, "DELETE") == 0)
    return parseDeleteSQL(statement);

  else if (statement.compare(0, 12, "CREATE TABLE") == 0)
    return parseCreateTableSQL(statement);

  return {};
}
