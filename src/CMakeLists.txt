

# Create a library from all source files
file(GLOB_RECURSE LIB_SOURCES 
    "utils/*.cpp"
    "core/*.cpp"
)

add_library(CPPNotenrechnerLib STATIC ${LIB_SOURCES})

target_include_directories(CPPNotenrechnerLib PUBLIC 
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/core
)