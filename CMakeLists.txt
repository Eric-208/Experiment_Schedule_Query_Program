cmake_minimum_required(VERSION 3.16)
project(esqp VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(MSVC)
	add_compile_options(/utf-8)
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

set(ESQP_LIB_SOURCES
	business_logic.c
	data_processing_utils.c
	get_exp_stu_config.c
	get_group_num_business.c
	input_utils.c
	print_exp_utils.c
	program_utils.c
)

add_executable(esqp
	${ESQP_LIB_SOURCES}
	main.c
)

target_include_directories(esqp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
	target_compile_options(esqp PRIVATE /W4)
else()
	target_compile_options(esqp PRIVATE -Wall -Wextra)
endif()

add_custom_command(
	TARGET esqp POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory
		${CMAKE_SOURCE_DIR}/data
		$<TARGET_FILE_DIR:esqp>/data
	COMMENT "Copying data files to output directory"
)

option(ESQP_BUILD_TESTS "Build unit tests" ON)

if(ESQP_BUILD_TESTS)
	enable_testing()

	add_executable(esqp_tests
		${ESQP_LIB_SOURCES}
		tests/test_runner.c
		tests/test_helpers.c
		tests/test_safe_str_to_int.c
		tests/test_input_utils.c
		tests/test_data_loading.c
		tests/test_close_names.c
	)

	target_include_directories(esqp_tests PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}
		${CMAKE_CURRENT_SOURCE_DIR}/tests
	)

	target_compile_definitions(esqp_tests PRIVATE
		"ESQP_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\""
	)

	if(MSVC)
		target_compile_options(esqp_tests PRIVATE /W4)
	else()
		target_compile_options(esqp_tests PRIVATE -Wall -Wextra)
	endif()

	add_test(NAME esqp_unit_tests COMMAND esqp_tests)
endif()
