foreach(INNER_TEST_NAME IN ITEMS test_log_buffer test_log_formatter)
  add_executable("${INNER_TEST_NAME}" "${INNER_TEST_NAME}.cpp")
  target_link_libraries("${INNER_TEST_NAME}" PRIVATE overseas Threads::Threads)
  target_include_directories("${INNER_TEST_NAME}"
    PRIVATE "${PROJECT_SOURCE_DIR}/overseas/src")
  set_target_properties("${INNER_TEST_NAME}"
    PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${OVERSEAS_TEST_OUTPUT_DIRECTORY}")

  foreach(CONFIG IN LISTS CMAKE_CONFIGURATION_TYPES)
    string(TOUPPER "${CONFIG}" CONFIG_UPPER)
    set_target_properties("${INNER_TEST_NAME}" PROPERTIES
      "RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER}"
      "${OVERSEAS_TEST_OUTPUT_DIRECTORY}"
    )
  endforeach()
endforeach()

add_test(NAME test_log_buffer COMMAND test_log_buffer ${OVERSEAS_BENCHMARK_COUNT})
add_test(NAME test_log_formatter COMMAND test_log_formatter)
