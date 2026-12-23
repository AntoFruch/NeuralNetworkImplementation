add_executable(xor XOR.cpp)
target_link_libraries(xor PRIVATE core)

add_custom_target(copy-resources ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        ${CMAKE_CURRENT_BINARY_DIR}/resources
        COMMENT "Copying project resources...")

add_executable(digits digits.cpp)
target_link_libraries(digits PRIVATE image core)

add_dependencies(digits copy-resources)
