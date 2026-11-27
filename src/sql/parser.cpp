#include "parser.hpp"

#include <stdexcept>

Statement parseIntoInsertStatement(const std::vector<SqlToken> &tokens) {
  InsertStatement statement;

  size_t offset = 2;
  statement.table_name = tokens[offset].value;
  offset += 2;

  while (offset < tokens.size() && tokens[offset].token != Token::RIGHT_PAREN) {
    statement.columns.push_back(tokens[offset].value);
    ++offset;

    if (offset < tokens.size() && tokens[offset].token == Token::COMMA) {
      ++offset;
    }
  }

  offset += 3;

  while (offset < tokens.size() && tokens[offset].token != Token::RIGHT_PAREN) {
    statement.values.push_back({tokens[offset].token, tokens[offset].value});
    ++offset;

    if (offset < tokens.size() && tokens[offset].token == Token::COMMA) {
      ++offset;
    }
  }

  return statement;
}

Statement parseIntoSelectStatement(const std::vector<SqlToken> &tokens) {
  SelectStatement statement;

  size_t offset = 1;

  if (tokens[offset].token == Token::STAR) {
    statement.columns.push_back("*");
    ++offset;
  } else {
    while (offset < tokens.size() && tokens[offset].token != Token::FROM) {
      statement.columns.push_back(tokens[offset].value);
      ++offset;

      if (tokens[offset].token == Token::COMMA) {
        ++offset;
      }
    }
  }

  offset += 1;
  statement.table_name = tokens[offset].value;
  ++offset;

  if (offset < tokens.size() && tokens[offset].token == Token::WHERE) {
    ++offset;

    statement.condition.key = tokens[offset].value;
    offset += 2;

    statement.condition.value = {tokens[offset].token, tokens[offset].value};
  }

  return statement;
}

Statement parseIntoUpdateStatement(const std::vector<SqlToken> &tokens) {
  UpdateStatement statement;

  size_t offset = 1;

  statement.table_name = tokens[offset].value;
  offset += 2;

  while (offset < tokens.size() && tokens[offset].token != Token::WHERE) {
    statement.columns.push_back(tokens[offset].value);
    offset += 2;

    statement.values.push_back({tokens[offset].token, tokens[offset].value});
    ++offset;

    if (tokens[offset].token == Token::COMMA) {
      ++offset;
    }
  }

  if (offset < tokens.size() && tokens[offset].token == Token::WHERE) {
    ++offset;

    statement.condition.key = tokens[offset].value;
    offset += 2;

    statement.condition.value = {tokens[offset].token, tokens[offset].value};
  }

  return statement;
}

Statement parseIntoDeleteStatement(const std::vector<SqlToken> &tokens) {
  DeleteStatement statement;

  size_t offset = 2;

  statement.table_name = tokens[offset].value;
  ++offset;

  if (offset < tokens.size() && tokens[offset].token == Token::WHERE) {
    ++offset;

    statement.condition.key = tokens[offset].value;
    offset += 2;

    statement.condition.value = {tokens[offset].token, tokens[offset].value};
  }

  return statement;
}

Statement parseIntoCreateTableStatement(const std::vector<SqlToken> &tokens) {
  CreateTableStatement statement;

  size_t offset = 2;
  statement.table_name = tokens[offset].value;
  offset += 1;

  if (offset < tokens.size() && tokens[offset].token == Token::LEFT_PAREN) {
    ++offset;
  }

  while (offset < tokens.size() && tokens[offset].token != Token::RIGHT_PAREN) {
    ColumnSchema column;
    column.name = tokens[offset].value;
    ++offset;

    while (offset < tokens.size() && tokens[offset].token != Token::COMMA &&
           tokens[offset].token != Token::RIGHT_PAREN) {
      switch (tokens[offset].token) {
      case Token::TYPE_INT:
        column.type = 0;
        break;
      case Token::TYPE_BIGINT:
        column.type = 0;
        break;
      case Token::TYPE_FLOAT:
      case Token::TYPE_DOUBLE:
      case Token::TYPE_VARCHAR:
      case Token::TYPE_TEXT:
      case Token::TYPE_BLOB:
        column.type = std::string{};
        break;
      case Token::TYPE_BOOLEAN:
        column.type = false;
        break;
      default:
        break;
      }

      ++offset;
    }

    statement.columns.push_back(column);

    if (offset < tokens.size() && tokens[offset].token == Token::COMMA) {
      ++offset;
    }
  }

  return statement;
}

Statement parseIntoShowTablesStatement(const std::vector<SqlToken> &) {
  return ShowTablesStatement{};
}

Statement parseIntoDescribeTableStatement(const std::vector<SqlToken> &tokens) {
  DescribeTableStatement statement;
  const size_t table_name_offset =
      tokens.size() > 1 && tokens[1].token == Token::TABLE ? 2 : 1;
  if (tokens.size() > table_name_offset && tokens[table_name_offset].token == Token::IDENTIFIER) {
    statement.table_name = tokens[table_name_offset].value;
  }
  return statement;
}

Statement parseIntoStatement(const std::vector<SqlToken> &tokens) {
  switch (tokens[0].token) {
  case Token::SHOW:
    return parseIntoShowTablesStatement(tokens);

  case Token::DESCRIBE:
    return parseIntoDescribeTableStatement(tokens);

  case Token::INSERT:
    return parseIntoInsertStatement(tokens);

  case Token::SELECT:
    return parseIntoSelectStatement(tokens);

  case Token::UPDATE:
    return parseIntoUpdateStatement(tokens);

  case Token::DELETE:
    return parseIntoDeleteStatement(tokens);

  case Token::CREATE:
    return parseIntoCreateTableStatement(tokens);
  }

  throw std::invalid_argument("Unsupported SQL statement");
}
