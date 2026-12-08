#tests specific to exp2cxx

set(unitary_dir ${SC_SOURCE_DIR}/test/unitary_schemas)

add_test(NAME build_exp2cxx
  WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
  COMMAND ${CMAKE_COMMAND} --build .
  --target exp2cxx
  --config $<CONFIGURATION>
  )

# each test runs exp2cxx in a directory of its own, so tests run in
# parallel do not overwrite each other's output
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/unique_qualifiers)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/inverse_qualifiers)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/attribute_bound)

add_test(NAME test_exp2cxx_unique_qualifiers
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/unique_qualifiers
  COMMAND ${CMAKE_COMMAND} -DEXE=$<TARGET_FILE:exp2cxx>
  -DINFILE=${unitary_dir}/unique_qualifiers.exp
  -P ${CMAKE_CURRENT_SOURCE_DIR}/unique_qualifiers.cmake
 )

add_test(NAME test_exp2cxx_inverse_qualifiers
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/inverse_qualifiers
  COMMAND ${CMAKE_COMMAND} -DEXE=$<TARGET_FILE:exp2cxx>
  -DINFILE=${unitary_dir}/inverse_qualifiers.exp
  -P ${CMAKE_CURRENT_SOURCE_DIR}/inverse_qualifiers.cmake
 )
add_test(NAME test_exp2cxx_attribute_bound
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/attribute_bound
  COMMAND ${CMAKE_COMMAND} -DEXE=$<TARGET_FILE:exp2cxx>
  -DINFILE=${unitary_dir}/aggregate_bound_attribute.exp
  -P ${CMAKE_CURRENT_SOURCE_DIR}/attribute_bound.cmake
 )
add_test(NAME test_exp2cxx_chunked_output
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
  COMMAND ${CMAKE_COMMAND} -DEXE=$<TARGET_FILE:exp2cxx>
  -DINFILE=${unitary_dir}/select_data_type.exp
  -P ${CMAKE_CURRENT_SOURCE_DIR}/chunked_output.cmake
 )
add_test(NAME test_exp2cxx_api_version
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
  COMMAND ${CMAKE_COMMAND} -DEXE=$<TARGET_FILE:exp2cxx>
  -DINFILE=${unitary_dir}/select_data_type.exp
 -P ${CMAKE_CURRENT_SOURCE_DIR}/api_version.cmake
 )
add_test(NAME test_exp2cxx_stable_output
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
  COMMAND ${CMAKE_COMMAND} -DEXE=$<TARGET_FILE:exp2cxx>
  -DINFILE=${unitary_dir}/select_data_type.exp
  -DBOUND_INFILE=${unitary_dir}/array_bounds_expr.exp
  -P ${CMAKE_CURRENT_SOURCE_DIR}/stable_output.cmake
 )
set_tests_properties(test_exp2cxx_unique_qualifiers
  test_exp2cxx_inverse_qualifiers test_exp2cxx_attribute_bound test_exp2cxx_chunked_output
  test_exp2cxx_api_version test_exp2cxx_stable_output
  PROPERTIES DEPENDS build_exp2cxx)

# Local Variables:
# tab-width: 8
# mode: cmake
# indent-tabs-mode: t
# End:
# ex: shiftwidth=2 tabstop=8
