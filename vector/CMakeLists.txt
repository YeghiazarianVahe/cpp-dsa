add_executable(vector_tests
  src/dsa_vector.cpp
  tests/test_dsa_vector.cpp
)
target_include_directories(vector_tests PRIVATE include)
target_compile_options(vector_tests PRIVATE
  -Wall -Wextra -Wpedantic -Wconversion -g -fsanitize=address,undefined)
target_link_options(vector_tests PRIVATE -fsanitize=address,undefined)
target_link_libraries(vector_tests PRIVATE Catch2::Catch2WithMain)

include(Catch)
catch_discover_tests(vector_tests)
