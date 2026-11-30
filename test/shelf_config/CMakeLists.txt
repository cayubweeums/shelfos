add_executable(ShelfConfigTest
  ShelfConfigTest.cpp
  ${REPO_ROOT}/src/util/ShelfConfig.cpp
  ${REPO_ROOT}/src/util/UrlUtils.cpp
)

target_include_directories(ShelfConfigTest PRIVATE
  ${REPO_ROOT}/src/util
)

target_link_libraries(ShelfConfigTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(ShelfConfigTest)
