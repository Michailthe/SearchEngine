add_executable(search_engine_tests test_search.cpp)

target_link_libraries(search_engine_tests PRIVATE search_engine_lib)

target_include_directories(search_engine_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

set_target_properties(search_engine_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
