cmake_minimum_required(VERSION 3.13)

# Pull in Pico SDK
include(pico_sdk_import.cmake)

project(test C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ffunction-sections -fdata-sections -Wl,--gc-sections") #garbage collection

# Initialize the Pico SDK
pico_sdk_init()


# === Your executable ===
add_executable(test
    test.c ssd1306/ssd1306.c
)
target_include_directories(test PRIVATE ${PROJECT_SOURCE_DIR}/ssd1306)

# Link libraries
target_link_libraries(test
    pico_stdlib
    hardware_i2c     # or hardware_spi depending on your display
    hardware_pwm
) 

# Enable USB output (optional)
# Create UF2 file
pico_add_extra_outputs(test)
