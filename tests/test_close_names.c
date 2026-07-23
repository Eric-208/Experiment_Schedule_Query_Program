// test_close_names.c

#include <stdio.h>

#include "minitest.h"
#include "test_helpers.h"
#include "get_exp_stu_config.h"
#include "data_processing_utils.h"

#ifndef ESQP_SOURCE_DIR
#define ESQP_SOURCE_DIR "."
#endif

void test_close_names(void)
{
	char fixture_path[512] = { 0 };

	TEST_BEGIN("get_close_names on sample data");
	snprintf(fixture_path, sizeof(fixture_path), "%s/data", ESQP_SOURCE_DIR);
	test_set_data_paths(fixture_path);

	LoadExpStuConfigRetVal ret = load_exp_stu_config();
	TEST_ASSERT_EQ_INT(LOAD_EXP_STU_CONFIG_SUCCESS, ret);

	CloseStuNameList list = get_close_names("同学");
	TEST_ASSERT_EQ_INT(0, list.error);
	TEST_ASSERT(list.name_dist1[0] != NULL || list.name_dist2[0] != NULL);

	list = get_close_names("完全不存在");
	TEST_ASSERT_EQ_INT(0, list.error);
	TEST_ASSERT(list.name_dist1[0] == NULL);
	TEST_ASSERT(list.name_dist2[0] == NULL);
}
