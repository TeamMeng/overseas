file(GLOB OVERSEAS_TEST_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cc"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cxx"
)

list(SORT OVERSEAS_TEST_SOURCES)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

set(OVERSEAS_TEST_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin/tests")
set(OVERSEAS_BENCHMARK_COUNT 10000)

foreach(TEST_SOURCE IN LISTS OVERSEAS_TEST_SOURCES)
  get_filename_component(TEST_NAME "${TEST_SOURCE}" NAME_WLE)

  if(TARGET "${TEST_NAME}")
    message(FATAL_ERROR
      "Cannot create test target '${TEST_NAME}': "
      "a target with that name already exists"
    )
  endif()

  add_executable("${TEST_NAME}" "${TEST_SOURCE}")
  target_link_libraries("${TEST_NAME}" PRIVATE overseas Threads::Threads)

  set_target_properties("${TEST_NAME}" PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${OVERSEAS_TEST_OUTPUT_DIRECTORY}"
  )

  foreach(CONFIG IN LISTS CMAKE_CONFIGURATION_TYPES)
    string(TOUPPER "${CONFIG}" CONFIG_UPPER)
    set_target_properties("${TEST_NAME}" PROPERTIES
      "RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER}"
        "${OVERSEAS_TEST_OUTPUT_DIRECTORY}"
    )
  endforeach()

  if(TEST_NAME STREQUAL "test_lock" OR TEST_NAME STREQUAL "test_mutex")
    add_test(NAME "${TEST_NAME}" COMMAND "${TEST_NAME}" ${OVERSEAS_BENCHMARK_COUNT})
  else()
    add_test(NAME "${TEST_NAME}" COMMAND "${TEST_NAME}")
  endif()
endforeach()

add_subdirectory(inner_tests)
