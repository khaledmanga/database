#include "lexer.hpp"

namespace {

Token keyword_token(const std::string &word) {
  std::string upper = word;
  for (char &character : upper) {
    character = static_cast<char>(std::toupper(static_cast<unsigned char>(character)));
  }

  if (upper == "CREATE") return Token::CREATE;
  if (upper == "TABLE" || upper == "TABLES") return Token::TABLE;
  if (upper == "SHOW") return Token::SHOW;
  if (upper == "DESCRIBE") return Token::DESCRIBE;
  if (upper == "INSERT") return Token::INSERT;
  if (upper == "INTO") return Token::INTO;
  if (upper == "VALUES") return Token::VALUES;
  if (upper == "SELECT") return Token::SELECT;
  if (upper == "UPDATE") return Token::UPDATE;
  if (upper == "SET") return Token::SET;
  if (upper == "DELETE") return Token::DELETE;
  if (upper == "FROM") return Token::FROM;
  if (upper == "WHERE") return Token::WHERE;
  if (upper == "INT") return Token::TYPE_INT;
  if (upper == "BIGINT") return Token::TYPE_BIGINT;
  if (upper == "FLOAT") return Token::TYPE_FLOAT;
  if (upper == "DOUBLE") return Token::TYPE_DOUBLE;
  if (upper == "VARCHAR") return Token::TYPE_VARCHAR;
  if (upper == "TEXT") return Token::TYPE_TEXT;
  if (upper == "BOOLEAN") return Token::TYPE_BOOLEAN;
  if (upper == "BLOB") return Token::TYPE_BLOB;
  if (upper == "TRUE" || upper == "FALSE") return Token::BOOLEAN_LITERAL;
  if (upper == "NULL") return Token::NULL_KEYWORD;
  return Token::IDENTIFIER;
}

std::vector<SqlToken> tokenize(const std::string &sql) {
  std::vector<SqlToken> tokens;

  for (size_t offset = 0; offset < sql.size();) {
    const unsigned char character = static_cast<unsigned char>(sql[offset]);
    if (std::isspace(character)) {
      ++offset;
      continue;
    }

    if (std::isalpha(character) || character == '_') {
      const size_t start = offset++;
      while (offset < sql.size()) {
        const unsigned char next = static_cast<unsigned char>(sql[offset]);
        if (!std::isalnum(next) && next != '_') break;
        ++offset;
      }

      const std::string word = sql.substr(start, offset - start);
      tokens.push_back({keyword_token(word), word});
      continue;
    }

    if (std::isdigit(character) ||
        (sql[offset] == '-' && offset + 1 < sql.size() &&
         std::isdigit(static_cast<unsigned char>(sql[offset + 1])))) {
      const size_t start = offset++;
      while (offset < sql.size() &&
             std::isdigit(static_cast<unsigned char>(sql[offset]))) {
        ++offset;
      }
      tokens.push_back({Token::INTEGER_LITERAL, sql.substr(start, offset - start)});
      continue;
    }

    if (sql[offset] == '\'' || sql[offset] == '"') {
      const char quote = sql[offset++];
      const size_t start = offset;
      while (offset < sql.size() && sql[offset] != quote) {
        ++offset;
      }
      tokens.push_back({Token::STRING_LITERAL, sql.substr(start, offset - start)});
      if (offset < sql.size()) {
        ++offset;
      }
      continue;
    }

    Token token = Token::UNKNOWN;
    switch (sql[offset]) {
    case '*': token = Token::STAR; break;
    case '(': token = Token::LEFT_PAREN; break;
    case ')': token = Token::RIGHT_PAREN; break;
    case ',': token = Token::COMMA; break;
    case '=': token = Token::EQUAL; break;
    case ';': token = Token::SEMICOLON; break;
    case '.': token = Token::DOT; break;
    default: break;
    }
    tokens.push_back({token, std::string(1, sql[offset])});
    ++offset;
  }

  return tokens;
}

} // namespace

std::vector<SqlToken> parseInsertSQL(const std::string &raw_sql) { return tokenize(raw_sql); }
std::vector<SqlToken> parseUpdateSQL(const std::string &raw_sql) { return tokenize(raw_sql); }
std::vector<SqlToken> parseDeleteSQL(const std::string &raw_sql) { return tokenize(raw_sql); }
std::vector<SqlToken> parseSelectSQL(const std::string &raw_sql) { return tokenize(raw_sql); }
std::vector<SqlToken> parseCreateTableSQL(const std::string &raw_sql) { return tokenize(raw_sql); }
std::vector<SqlToken> parseShowTablesSQL(const std::string &raw_sql) { return tokenize(raw_sql); }
std::vector<SqlToken> parseDescribeTableSQL(const std::string &raw_sql) { return tokenize(raw_sql); }
std::vector<SqlToken> parser(const std::string &raw_sql) { return tokenize(raw_sql); }
