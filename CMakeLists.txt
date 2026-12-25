cmake_minimum_required(VERSION 3.19)
project(BigIntPredicate LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(BigIntPredicate
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    biginteger.cpp
    biginteger.h
)

target_link_libraries(BigIntPredicate
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS BigIntPredicate
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET BigIntPredicate
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

enable_testing()

add_executable(test_bigint tests/test_bigint.cpp biginteger.cpp)
target_include_directories(test_bigint PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME geometry.bigint COMMAND test_bigint)

add_executable(test_predicate tests/test_predicate.cpp biginteger.cpp)
target_include_directories(test_predicate PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME geometry.predicates COMMAND test_predicate)

add_executable(test_segments tests/test_segments.cpp)
add_test(NAME geometry.segments COMMAND test_segments)
