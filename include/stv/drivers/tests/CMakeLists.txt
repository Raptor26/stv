cmake_minimum_required(VERSION 3.23)

project(test_stv_drivers)

find_package(Catch2 REQUIRED)
find_package(FakeIt REQUIRED)

add_executable(${PROJECT_NAME} test_mc3479.cpp test_qma6100_regs.cpp
                               test_qma6100.cpp test_mmc3630kj.cpp
                               test_mmc56xx.cpp test_qmc5883l.cpp
                               test_rm3100.cpp test_qmc5883p.cpp
                               test_icm42688p_regs.cpp test_icm42688p.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE Catch2::Catch2WithMain
                                              FakeIt::FakeIt-catch stv::stv)
stv_enable_utf8_manifest(${PROJECT_NAME})
catch_discover_tests(${PROJECT_NAME})

stv_add_pedantic_compile_options_and_features(${PROJECT_NAME})

if(CLANG_TIDY_ENABLE)
  find_program(CLANG_TIDY_EXE NAMES clang-tidy)
  if(CLANG_TIDY_EXE)
    set(DO_CLANG_TIDY "${CLANG_TIDY_EXE}")
    set_target_properties(${PROJECT_NAME} PROPERTIES CXX_CLANG_TIDY
                                                     "${DO_CLANG_TIDY}")
  else()
    message(FATAL_ERROR "clang-tidy not found.")
  endif()
endif()

if(ASAN_ENABLE)
  target_compile_options(${PROJECT_NAME} PRIVATE ${ASAN_SANITIZER_FLAGS})
  target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=address,undefined)
endif()
