// test_runner.c

#include <stdio.h>

#include "minitest.h"

int g_tests_run = 0;
int g_tests_failed = 0;
const char* g_current_test = NULL;

void test_safe_str_to_int(void);
void test_input_utils(void);
void test_data_loading(void);
void test_close_names(void);

int main(void)
{
	printf("Running ESQP unit tests...\n");

	test_safe_str_to_int();
	test_input_utils();
	test_data_loading();
	test_close_names();

	return minitest_report();
}

int minitest_report(void)
{
	printf(
		"\n%d assertion(s) checked, %d failure(s).\n",
		g_tests_run,
		g_tests_failed
	);
	return g_tests_failed == 0 ? 0 : 1;
}
