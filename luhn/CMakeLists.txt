cmake_minimum_required(VERSION 3.16)

project(luhn LANGUAGES C)

add_executable(luhn main.c)

include(GNUInstallDirs)
install(TARGETS luhn
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
