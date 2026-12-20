add_library(${SORT_LIB} SHARED sort.cpp sort.hpp)
target_include_directories(${SORT_LIB} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
set_target_properties(${SORT_LIB} PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
