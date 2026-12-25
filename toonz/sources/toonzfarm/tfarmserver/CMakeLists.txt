include_directories(
    ../include
)

add_executable(tfarmserver
    tfarmserver.cpp
)

target_link_libraries(tfarmserver
    Qt6::Core Qt6::Core5Compat
    tfarm
)
