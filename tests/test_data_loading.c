// test_data_loading.c

#include <stdio.h>

#include "minitest.h"
#include "test_helpers.h"
#include "get_exp_stu_config.h"

#ifndef ESQP_SOURCE_DIR
#define ESQP_SOURCE_DIR "."
#endif

void test_data_loading(void)
{
	char fixture_path[512] = { 0 };

	TEST_BEGIN("load minimal fixture");
	snprintf(
		fixture_path,
		sizeof(fixture_path),
		"%s/tests/fixtures/minimal",
		ESQP_SOURCE_DIR
	);
	test_set_data_paths(fixture_path);

	LoadExpStuConfigRetVal ret = load_exp_stu_config();
	TEST_ASSERT_EQ_INT(LOAD_EXP_STU_CONFIG_SUCCESS, ret);
	TEST_ASSERT_EQ_INT(3, handout_total_exp_num);
	TEST_ASSERT_EQ_INT(5, arrangement_total_exp_num);
	TEST_ASSERT_EQ_INT(2, total_group_num);
	TEST_ASSERT_EQ_INT(2, total_stu_num);

	TEST_BEGIN("load bundled sample data");
	snprintf(fixture_path, sizeof(fixture_path), "%s/data", ESQP_SOURCE_DIR);
	test_set_data_paths(fixture_path);
	ret = load_exp_stu_config();
	TEST_ASSERT_EQ_INT(LOAD_EXP_STU_CONFIG_SUCCESS, ret);
	TEST_ASSERT_EQ_INT(11, handout_total_exp_num);
	TEST_ASSERT_EQ_INT(16, arrangement_total_exp_num);
	TEST_ASSERT_EQ_INT(12, total_group_num);
	TEST_ASSERT_EQ_INT(27, total_stu_num);

	TEST_BEGIN("reject invalid schedule fixture");
	snprintf(
		fixture_path,
		sizeof(fixture_path),
		"%s/tests/fixtures/bad_schedule",
		ESQP_SOURCE_DIR
	);
	test_set_data_paths(fixture_path);
	ret = load_exp_stu_config();
	TEST_ASSERT_EQ_INT(LOAD_EXP_STU_CONFIG_ERR_PARSE, ret);
}
