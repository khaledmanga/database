#include "help.hpp"

#include <iostream>

void print_help() {
  std::cout << R"(cli-db - Database Management CLI

COMMANDS:
    create <file>         Create a database file
    open <file>           Open an existing database
    use <file>            Select a database to use
    execute <SQL>         Execute SQL (CREATE, INSERT, SELECT, UPDATE, DELETE)
    show                  List tables
    describe <table>      Show table columns
    help                  Display this help
    exit, quit            Exit the CLI

EXAMPLE:
    create database.db
    use database.db
    execute CREATE TABLE users (id INT, name TEXT)
    execute INSERT INTO users (id, name) VALUES (1, 'Ada')
    execute SELECT * FROM users
    execute SELECT * FROM users WHERE id = 1
    show
    describe users
)";
}
