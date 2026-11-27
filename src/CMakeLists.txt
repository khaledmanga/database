include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

file(GLOB_RECURSE DBENGINE_SOURCES CONFIGURE_DEPENDS "*.cpp")
add_library(database-engine STATIC ${DBENGINE_SOURCES})
add_library(RadioDB::engine ALIAS database-engine)
set_target_properties(database-engine PROPERTIES
  EXPORT_NAME engine
  POSITION_INDEPENDENT_CODE ON
)
target_compile_features(database-engine PUBLIC cxx_std_17)
target_include_directories(database-engine PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

install(TARGETS database-engine
  EXPORT RadioDBTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/"
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)
install(EXPORT RadioDBTargets
  FILE RadioDBTargets.cmake
  NAMESPACE RadioDB::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/RadioDB
)

configure_package_config_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/../cmake/RadioDBConfig.cmake.in"
  "${CMAKE_CURRENT_BINARY_DIR}/RadioDBConfig.cmake"
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/RadioDB
)
write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/RadioDBConfigVersion.cmake"
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)
install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/RadioDBConfig.cmake"
  "${CMAKE_CURRENT_BINARY_DIR}/RadioDBConfigVersion.cmake"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/RadioDB
)