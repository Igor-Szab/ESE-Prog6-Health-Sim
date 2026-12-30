add_library(thermometer_firmware STATIC
    src/Thermometer.cpp
)

target_include_directories(
    thermometer_firmware
    PUBLIC
        include
)

target_compile_options(
    thermometer_firmware
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)