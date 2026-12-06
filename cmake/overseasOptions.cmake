add_library(overseas_option INTERFACE)

target_compile_options(overseas_option INTERFACE
  $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:
      -Wall
      -Wextra
      -Wpedantic
      -fno-strict-aliasing
  >
)

target_compile_options(overseas_option INTERFACE
  $<$<AND:$<PLATFORM_ID:Linux>,
    $<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>>:
        -fPIC
  >
)

target_link_options(overseas_option INTERFACE
  $<$<AND:$<PLATFORM_ID:Linux>,
    $<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>>>:
        -rdynamic
  >
)

target_compile_definitions(overseas_option INTERFACE
  $<$<CONFIG:Debug>:OVERSEAS_DEBUG>
)

target_compile_options(overseas_option INTERFACE
  $<$<CONFIG:Debug>:-O0>
  $<$<CONFIG:Debug>:-g3>
  $<$<CONFIG:Debug>:-ggdb>
)

target_compile_options(overseas_option INTERFACE
  $<$<CONFIG:Release>:-DENEBUG>
  $<$<CONFIG:Release>:-O2>
  $<$<CONFIG:Release>:-fno-omit-frame-pointer>

  $<$<CONFIG:RelWithDebInfo>:-DNDEBUG>
  $<$<CONFIG:RelWithDebInfo>:-O2>
  $<$<CONFIG:RelWithDebInfo>:-g>
  $<$<CONFIG:RelWithDebInfo>:-fno-omit-frame-pointer>
)

option(ENABLE_COVERAGE "Enable code coverage instrumentation" OFF)
if(ENABLE_COVERAGE)
  target_compile_options(overseas_option INTERFACE
    $<$<CONFIG:Debug>:-coverage>
  )
  target_link_options(overseas_options INTERFACE
    $<$<CONFIG:Debug>:-coverage>
  )
endif()
