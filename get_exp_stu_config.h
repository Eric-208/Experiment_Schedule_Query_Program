#pragma once
#ifndef GET_EXP_STU_CONFIG_H
#define GET_EXP_STU_CONFIG_H

#include <limits.h>				// For "INT_MAX"

#include "program_config.h"		// For "MAX_INPUT_LEN"

// Experiment related (capacity limits; actual counts are loaded at runtime)
#define MAX_HANDOUT_EXP_NUM 64
#define MAX_ARRANGEMENT_EXP_NUM 64

#define MAX_EXP_NAME_LEN 199
#if MAX_EXP_NAME_LEN <= 0 || MAX_EXP_NAME_LEN > INT_MAX
#error \
	Invalid max experiment name length. \
	Please reduce it to be positive and less than (or equal to) INT_MAX.
#endif

#define DEFAULT_MAX_DISPLAY_LEN 199

// Student related (capacity limits; actual counts are loaded at runtime)
#define MAX_STU_NUM 256
#define MAX_GROUP_NUM 64
#define MAX_HOLIDAY_WEEKS 32
#define MAX_GROUP_MEMBERS 8

extern int handout_total_exp_num;
extern int arrangement_total_exp_num;
extern int total_stu_num;
extern int total_group_num;
extern int total_holiday_weeks;

// Config of experiments and students
typedef struct ExperimentInformation {
	char exp_name[MAX_EXP_NAME_LEN];
	int period;
} ExpInfo;

typedef struct StudentInformation {
	char stu_name[MAX_INPUT_LEN];
	int group_num;
} StuInfo;

typedef struct HolidayInformation {
	char holiday_name[MAX_EXP_NAME_LEN];
	int week_idx;
} HolidayInfo;

extern ExpInfo exp_list[MAX_HANDOUT_EXP_NUM];
extern StuInfo stu_list[MAX_STU_NUM];
extern int exp_schedule[MAX_GROUP_NUM][MAX_ARRANGEMENT_EXP_NUM];
extern HolidayInfo holidays[MAX_HOLIDAY_WEEKS];

typedef enum LoadExperimentStudentConfigReturnValues {
	// Default value
	LOAD_EXP_STU_CONFIG_UNKNOWN = -99,

	// Successful situation
	LOAD_EXP_STU_CONFIG_SUCCESS = 0,

	// Errors
	LOAD_EXP_STU_CONFIG_ERR_OPEN_FILE = -1,
	LOAD_EXP_STU_CONFIG_ERR_PARSE = -2,
	LOAD_EXP_STU_CONFIG_ERR_COUNT = -3,
	LOAD_EXP_STU_CONFIG_ERR_INVALID_VALUE = -4,
} LoadExpStuConfigRetVal;

LoadExpStuConfigRetVal load_exp_stu_config(void);

// Functions to get experiment information
typedef enum GetArrangementExperimentListReturnValues {
	// Default value
	GET_ARRANGEMENT_EXP_LIST_UNKNOWN = -99,

	// Successful situation
	GET_ARRANGEMENT_EXP_LIST_SUCCESS = 0,

	// Errors
	GET_ARRANGEMENT_EXP_LIST_ERR_NULL_PTR = -1,
	GET_ARRANGEMENT_EXP_LIST_ERR_COUNT = -2,
} GetArrangementExpListRetVal;

GetArrangementExpListRetVal get_arrangement_exp_list(const char** arrangement_exp_list);

typedef enum GetHandoutExperimentListReturnValues {
	// Default value
	GET_HANDOUT_EXP_LIST_UNKNOWN = -99,

	// Successful situation
	GET_HANDOUT_EXP_LIST_SUCCESS = 0,

	// Errors
	GET_HANDOUT_EXP_LIST_ERR_NULL_PTR = -1,
} GetHandoutExpListRetVal;

GetHandoutExpListRetVal get_handout_exp_list(const char** handout_exp_list);

#endif	// GET_EXP_STU_CONFIG_H
