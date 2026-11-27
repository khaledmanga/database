#include "API/database.hpp"
#include "commands/help.hpp"

#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <variant>

namespace {

void print_result(const QueryResult &result) {
  for (size_t i = 0; i < result.columns.size(); ++i) {
    std::cout << (i ? " | " : "") << result.columns[i];
  }
  if (!result.columns.empty()) {
    std::cout << '\n';
  }

  for (const Record &record : result.records) {
    for (size_t i = 0; i < record.values.size(); ++i) {
      std::cout << (i ? " | " : "");
      std::visit([](const auto &value) { std::cout << value; }, record.values[i]);
    }
    std::cout << '\n';
  }

  if (result.columns.empty()) {
    std::cout << (result.affected_rows ? "Affected rows: " : "No result");
    if (result.affected_rows) {
      std::cout << result.affected_rows;
    }
    std::cout << '\n';
  } else if (result.records.empty()) {
    std::cout << "No rows returned.\n";
  }
}

} // namespace

int main() {
  std::unique_ptr<Database> database;
  std::string line;

  while (true) {
    std::cout << "cli-db> ";
    if (!std::getline(std::cin, line)) {
      break;
    }

    std::istringstream input(line);
    std::string command, argument;
    input >> command;
    input >> std::ws;
    std::getline(input, argument);

    if (command == "help") {
      print_help();
    } else if (command == "create") {
      if (argument.empty()) {
        std::cerr << "Usage: create <file>\n";
        continue;
      }

      try {
        if (std::filesystem::exists(argument)) {
          std::cerr << "File already exists: " << argument << '\n';
          continue;
        }

        database = std::make_unique<Database>(argument);
        std::cout << "Created and opened database: " << argument << '\n';
      } catch (const std::exception &error) {
        database.reset();
        std::cerr << "Could not create database: " << error.what() << '\n';
      }
    } else if (command == "open" || command == "use") {
      if (argument.empty()) {
        std::cerr << "Usage: " << command << " <file>\n";
        continue;
      }

      try {
        if (!std::filesystem::exists(argument)) {
          std::cerr << "Database file does not exist: " << argument << '\n';
          continue;
        }

        database = std::make_unique<Database>(argument);
        std::cout << "Using database: " << argument << '\n';
      } catch (const std::exception &error) {
        database.reset();
        std::cerr << "Could not open database: " << error.what() << '\n';
      }
    } else if (command == "execute" || command == "show" || command == "describe") {
      if (!database) {
        std::cerr << "Create or open a database first.\n";
        continue;
      }

      if (command == "show") {
        argument = "SHOW TABLES";
      } else if (command == "describe") {
        if (argument.empty()) {
          std::cerr << "Usage: describe <table>\n";
          continue;
        }
        argument = "DESCRIBE " + argument;
      } else if (argument.empty()) {
        std::cerr << "Usage: execute <SQL>\n";
        continue;
      }

      try {
        print_result(database->execute(argument));
      } catch (const std::exception &error) {
        std::cerr << "SQL error: " << error.what() << '\n';
      }
    } else if (command == "exit" || command == "quit") {
      break;
    } else if (!command.empty()) {
      std::cout << "Unknown command. Type 'help' for help.\n";
    }
  }

  return 0;
}
