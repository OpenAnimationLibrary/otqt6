include_directories(
    ../include
)

add_executable(tfarmcontroller
    tfarmcontroller.cpp
)

target_link_libraries(tfarmcontroller
    Qt6::Core Qt6::Core5Compat
    tfarm
)
