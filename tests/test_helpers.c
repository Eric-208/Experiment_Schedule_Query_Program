// test_helpers.c

#include "test_helpers.h"

#include <stdio.h>

#include "program_config.h"

void test_set_data_paths(const char* data_dir)
{
	snprintf(g_path_experiments, sizeof(g_path_experiments), "%s/experiments.txt", data_dir);
	snprintf(g_path_students, sizeof(g_path_students), "%s/students.txt", data_dir);
	snprintf(g_path_schedule, sizeof(g_path_schedule), "%s/schedule.txt", data_dir);
	snprintf(g_path_holidays, sizeof(g_path_holidays), "%s/holidays.txt", data_dir);
}
