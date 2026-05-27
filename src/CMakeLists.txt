add_library(search_engine_lib STATIC
    InvertedIndex.cpp
    SearchServer.cpp
    ConverterJSON.cpp
)

target_include_directories(search_engine_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

add_executable(search_engine main.cpp)

target_link_libraries(search_engine PRIVATE search_engine_lib)

target_include_directories(search_engine PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# Явно указываем, что exe должен быть в ${CMAKE_BINARY_DIR}
set_target_properties(search_engine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
