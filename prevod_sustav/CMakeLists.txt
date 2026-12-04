cmake_minimum_required(VERSION 3.16)

project(prevod_sustav LANGUAGES C)

add_executable(prevod_sustav main.c)

include(GNUInstallDirs)
install(TARGETS prevod_sustav
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
