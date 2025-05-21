set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests")

add_executable(ir_test test_ir_decoder.cpp)

add_test(NAME ir_test COMMAND ir_test)
