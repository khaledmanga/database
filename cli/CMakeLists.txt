file(GLOB_RECURSE CLI_SOURCES "*.cpp")

add_executable(cli-db ${CLI_SOURCES})
target_link_libraries(cli-db PRIVATE RadioDB::engine)
install(TARGETS cli-db RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
