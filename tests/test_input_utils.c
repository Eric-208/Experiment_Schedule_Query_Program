// test_input_utils.c

#include <string.h>

#include "minitest.h"
#include "input_utils.h"

void test_input_utils(void)
{
	TEST_BEGIN("convert_fullwidth_digits_to_halfwidth");

	char buffer[32] = { 0 };

	strcpy(buffer, "10");
	convert_fullwidth_digits_to_halfwidth(buffer);
	TEST_ASSERT_STR_EQ("10", buffer);

	// UTF-8 full-width "１０"
	unsigned char fullwidth_ten[] = {
		0xEF, 0xBC, 0x91,
		0xEF, 0xBC, 0x90,
		'\0'
	};
	memcpy(buffer, fullwidth_ten, sizeof(fullwidth_ten));
	convert_fullwidth_digits_to_halfwidth(buffer);
	TEST_ASSERT_STR_EQ("10", buffer);
}
