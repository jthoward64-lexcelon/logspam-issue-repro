cmake_minimum_required(VERSION 3.16)

# Find Python3 for code generation scripts
find_package(Python3 REQUIRED)


set(SDKCONFIG_DEFAULTS
    "sdkconfig-files/sdkconfig.defaults.common"
)

set(SDKCONFIG "${CMAKE_BINARY_DIR}/sdkconfig")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
idf_build_set_property(MINIMAL_BUILD ON)

project(logspam-repro)
