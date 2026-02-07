# Main application
add_executable(CPPNotenrechner main.cpp)
target_link_libraries(CPPNotenrechner PRIVATE CPPNotenrechnerLib)

# Copy SDL2.dll automatically
add_custom_command(
    TARGET CPPNotenrechner POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:SDL2::SDL2>"
        $<TARGET_FILE_DIR:CPPNotenrechner>
)

# Copy grades
add_custom_command(
    TARGET CPPNotenrechner POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:SDL2::SDL2>"
        $<TARGET_FILE_DIR:CPPNotenrechner>
)

# Add other executables simmilarly