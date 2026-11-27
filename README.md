# database

Build the project and run `cli-db`. At the prompt:

- `create <file>` creates and opens a database.
- `open <file>` opens an existing database.
- `use <file>` selects an existing database for subsequent commands.
- `execute <SQL>` runs a SQL statement, including `CREATE TABLE`, `INSERT`,
  `SELECT`, `UPDATE`, and `DELETE`.
- `show` lists tables; `describe <table>` displays a table's columns.
- `help` lists commands; `exit` or `quit` closes the CLI.

## Build and install the libraries

The database engine and server are separate static libraries, installable as
CMake packages:

```sh
cmake -S database -B build/database -DCMAKE_INSTALL_PREFIX=/path/to/install
cmake --build build/database
cmake --install build/database

cmake -S server -B build/server -DSERVER_BUILD_TESTS=OFF \
  -DCMAKE_INSTALL_PREFIX=/path/to/install
cmake --build build/server
cmake --install build/server
```

Use the installed libraries from another CMake project:

```cmake
find_package(RadioDB CONFIG REQUIRED)
find_package(Server CONFIG REQUIRED)

target_link_libraries(my_app PRIVATE RadioDB::engine Server::core)
```

Set `CMAKE_PREFIX_PATH` to `/path/to/install` when configuring the consuming
project. The database engine header is `#include "API/database.hpp"`; server
headers include `#include "server/server.hpp"`.
