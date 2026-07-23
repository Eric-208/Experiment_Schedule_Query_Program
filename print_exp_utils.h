#pragma once
#ifndef PRINT_EXP_UTILS_H
#define PRINT_EXP_UTILS_H

#include "get_exp_stu_config.h"
#include "program_config.h"

int get_display_width(const char* str);

int get_max_width(const char** handout_exp_list);

#define GET_HANDOUT_EXP_NUM_FAILED -1

typedef enum GetNumberByNameReturnValues {
	// Default value
	GET_NUM_BY_NAME_UNKNOWN = -99,

	// Successful situation
	GET_NUM_BY_NAME_SUCCESS = 0,

	// Errors
	GET_NUM_BY_NAME_NULL_PTR = -1,
	GET_NUM_BY_NAME_NOT_FOUND = -2,
} GetNumByNameRetVal;

GetNumByNameRetVal get_group_num_by_name(
	int* dest_group_num,
	const char* target_name,
	const StuInfo* student_list,
	const int student_list_len
);

typedef enum PrintExperimentScheduleReturnValues {
	// Default value
	PRINT_EXP_SCHEDULE_UNKNOWN = -99,

	// Successful situation
	PRINT_EXP_SCHEDULE_SUCCESS = 0,

	// Errors
	PRINT_EXP_SCHEDULE_ERR_NULL_PTR = -1,
	PRINT_EXP_SCHEDULE_ERR_INVALID_PARAM = -2,
	PRINT_EXP_SCHEDULE_ERR_GET_HANDOUT_EXP_NUM_FAILED = -3,
	PRINT_EXP_SCHEDULE_ERR_INVALID_HANDOUT_EXP_NUM = -4,
	PRINT_EXP_SCHEDULE_ERR_INVALID_ARRANGEMENT_EXP_NUM = -5,
	PRINT_EXP_SCHEDULE_ERR_INVALID_MEMBER_LIST = -6,
} PrintExpScheduleRetVal;

PrintExpScheduleRetVal print_exp_schedule(
	const char** arrangement_exp_list,
	const char** handout_exp_list,
	int group_num,
	const char* stu_name,
	int max_width
);

typedef enum ExportExperimentHtmlReturnValues {
	// Default value
	EXPORT_EXP_HTML_UNKNOWN = -99,

	// Successful situation
	EXPORT_EXP_HTML_SUCCESS = 0,

	// Errors
	EXPORT_EXP_HTML_ERR_NULL_PTR = -1,
	EXPORT_EXP_HTML_ERR_INVALID_PARAM = -2,
	EXPORT_EXP_HTML_ERR_GET_HANDOUT_EXP_NUM_FAILED = -3,
	EXPORT_EXP_HTML_ERR_INVALID_HANDOUT_EXP_NUM = -4,
	EXPORT_EXP_HTML_ERR_INVALID_ARRANGEMENT_EXP_NUM = -5,
	EXPORT_EXP_HTML_ERR_OPEN_FILE_FAILED = -6,
} ExportExpHtmlRetVal;

ExportExpHtmlRetVal export_exp_html(
	const char** arrangement_exp_list,
	const char** handout_exp_list,
	int group_num
);

#endif	// PRINT_EXP_UTILS_H
