// test_safe_str_to_int.c

#include "minitest.h"
#include "data_processing_utils.h"

void test_safe_str_to_int(void)
{
	TEST_BEGIN("safe_str_to_int");

	int value = 0;
	SafeStrToIntRetVal ret = safe_str_to_int(&value, "12", strlen("12"));
	TEST_ASSERT_EQ_INT(SAFE_STR_TO_INT_SUCCESS, ret);
	TEST_ASSERT_EQ_INT(12, value);

	ret = safe_str_to_int(&value, "0", strlen("0"));
	TEST_ASSERT_EQ_INT(SAFE_STR_TO_INT_SUCCESS, ret);
	TEST_ASSERT_EQ_INT(0, value);

	ret = safe_str_to_int(&value, "12a", strlen("12a"));
	TEST_ASSERT_EQ_INT(SAFE_STR_TO_INT_UNSAFE_STR, ret);

	ret = safe_str_to_int(NULL, "1", 1);
	TEST_ASSERT_EQ_INT(SAFE_STR_TO_INT_ERR_NULL_PTR, ret);

	ret = safe_str_to_int(&value, "1", 0);
	TEST_ASSERT_EQ_INT(SAFE_STR_TO_INT_ERR_INVALID_PARAM, ret);
}
