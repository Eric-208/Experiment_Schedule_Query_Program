// get_exp_stu_config.c
//
// 数据从 data/ 目录下的文本文件读取；详见各数据文件内的注释。

#include "get_exp_stu_config.h"

#include <stdio.h>	// For fprintf(), fgets(), fopen() and "stderr"
#include <stdlib.h>	// For atoi() and strtol()
#include <string.h>	// For strlen(), strncpy() and strchr()
#include <ctype.h>	// For isspace()
#include <stdbool.h>	// For "is_comment_or_empty()"

#include "program_config.h"

int handout_total_exp_num = 0;
int arrangement_total_exp_num = 0;
int total_stu_num = 0;
int total_group_num = 0;
int total_holiday_weeks = 0;

ExpInfo exp_list[MAX_HANDOUT_EXP_NUM] = { 0 };
StuInfo stu_list[MAX_STU_NUM] = { 0 };
int exp_schedule[MAX_GROUP_NUM][MAX_ARRANGEMENT_EXP_NUM] = { 0 };
HolidayInfo holidays[MAX_HOLIDAY_WEEKS] = { 0 };

static int trim_line(char* line)
{
	if (line == NULL)
	{
		return -1;
	}

	size_t len = strlen(line);
	while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
	{
		line[--len] = '\0';
	}

	size_t start = 0;
	while (line[start] != '\0' && isspace((unsigned char)line[start]))
	{
		start++;
	}

	if (start > 0)
	{
		memmove(line, line + start, strlen(line + start) + 1);
	}

	len = strlen(line);
	while (len > 0 && isspace((unsigned char)line[len - 1]))
	{
		line[--len] = '\0';
	}

	return (int)strlen(line);
}

static bool is_comment_or_empty(const char* line)
{
	if (line == NULL || line[0] == '\0')
	{
		return true;
	}

	while (*line != '\0' && isspace((unsigned char)*line))
	{
		line++;
	}

	return line[0] == '#' || line[0] == '\0';
}

static LoadExpStuConfigRetVal load_experiments(const char* file_path)
{
	FILE* fp = fopen(file_path, "r");
	if (fp == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: Failed to open experiment data file \"%s\".\n",
			__func__,
			file_path
		);
		return LOAD_EXP_STU_CONFIG_ERR_OPEN_FILE;
	}

	char line[512] = { 0 };
	int exp_idx = 0;
	int period_sum = 0;

	while (fgets(line, sizeof(line), fp) != NULL)
	{
		if (is_comment_or_empty(line))
		{
			continue;
		}

		if (exp_idx >= MAX_HANDOUT_EXP_NUM)
		{
			fprintf(
				stderr,
				"[%s] Error: Too many experiments in \"%s\" (max %d).\n",
				__func__,
				file_path,
				MAX_HANDOUT_EXP_NUM
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_COUNT;
		}

		char* sep = strchr(line, '|');
		if (sep == NULL)
		{
			fprintf(
				stderr,
				"[%s] Error: Invalid line in \"%s\": \"%s\"\n",
				__func__,
				file_path,
				line
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_PARSE;
		}

		*sep = '\0';
		trim_line(line);
		trim_line(sep + 1);

		if (line[0] == '\0' || sep[1] == '\0')
		{
			fprintf(
				stderr,
				"[%s] Error: Empty experiment name or period in \"%s\".\n",
				__func__,
				file_path
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_PARSE;
		}

		strncpy(
			exp_list[exp_idx].exp_name,
			line,
			sizeof(exp_list[exp_idx].exp_name) - 1
		);
		exp_list[exp_idx].exp_name[sizeof(exp_list[exp_idx].exp_name) - 1] = '\0';

		int period = atoi(sep + 1);
		if (period <= 0)
		{
			fprintf(
				stderr,
				"[%s] Error: Invalid experiment period \"%s\" in \"%s\".\n",
				__func__,
				sep + 1,
				file_path
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_INVALID_VALUE;
		}

		exp_list[exp_idx].period = period;
		period_sum += period;
		exp_idx++;
	}

	fclose(fp);

	if (exp_idx <= 0)
	{
		fprintf(
			stderr,
			"[%s] Error: No experiments found in \"%s\".\n",
			__func__,
			file_path
		);
		return LOAD_EXP_STU_CONFIG_ERR_COUNT;
	}

	if (period_sum <= 0 || period_sum > MAX_ARRANGEMENT_EXP_NUM)
	{
		fprintf(
			stderr,
			"[%s] Error: Total experiment periods (%d) must be between 1 and %d.\n",
			__func__,
			period_sum,
			MAX_ARRANGEMENT_EXP_NUM
		);
		return LOAD_EXP_STU_CONFIG_ERR_INVALID_VALUE;
	}

	handout_total_exp_num = exp_idx;
	arrangement_total_exp_num = period_sum;
	return LOAD_EXP_STU_CONFIG_SUCCESS;
}

static LoadExpStuConfigRetVal load_students(const char* file_path)
{
	FILE* fp = fopen(file_path, "r");
	if (fp == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: Failed to open student data file \"%s\".\n",
			__func__,
			file_path
		);
		return LOAD_EXP_STU_CONFIG_ERR_OPEN_FILE;
	}

	char line[512] = { 0 };
	int stu_idx = 0;

	while (fgets(line, sizeof(line), fp) != NULL)
	{
		if (is_comment_or_empty(line))
		{
			continue;
		}

		if (stu_idx >= MAX_STU_NUM)
		{
			fprintf(
				stderr,
				"[%s] Error: Too many students in \"%s\" (max %d).\n",
				__func__,
				file_path,
				MAX_STU_NUM
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_COUNT;
		}

		char* sep = strchr(line, '|');
		if (sep == NULL)
		{
			fprintf(
				stderr,
				"[%s] Error: Invalid line in \"%s\": \"%s\"\n",
				__func__,
				file_path,
				line
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_PARSE;
		}

		*sep = '\0';
		trim_line(line);
		trim_line(sep + 1);

		if (line[0] == '\0' || sep[1] == '\0')
		{
			fprintf(
				stderr,
				"[%s] Error: Empty student name or group number in \"%s\".\n",
				__func__,
				file_path
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_PARSE;
		}

		strncpy(
			stu_list[stu_idx].stu_name,
			line,
			sizeof(stu_list[stu_idx].stu_name) - 1
		);
		stu_list[stu_idx].stu_name[sizeof(stu_list[stu_idx].stu_name) - 1] = '\0';

		int group_num = atoi(sep + 1);
		if (group_num <= 0 || group_num > total_group_num)
		{
			fprintf(
				stderr,
				"[%s] Error: Invalid group number \"%s\" for student \"%s\" in \"%s\" (valid: 1~%d).\n",
				__func__,
				sep + 1,
				line,
				file_path,
				total_group_num
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_INVALID_VALUE;
		}

		stu_list[stu_idx].group_num = group_num;
		stu_idx++;
	}

	fclose(fp);

	if (stu_idx <= 0)
	{
		fprintf(
			stderr,
			"[%s] Error: No students found in \"%s\".\n",
			__func__,
			file_path
		);
		return LOAD_EXP_STU_CONFIG_ERR_COUNT;
	}

	total_stu_num = stu_idx;
	return LOAD_EXP_STU_CONFIG_SUCCESS;
}

static LoadExpStuConfigRetVal load_schedule(const char* file_path)
{
	FILE* fp = fopen(file_path, "r");
	if (fp == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: Failed to open schedule data file \"%s\".\n",
			__func__,
			file_path
		);
		return LOAD_EXP_STU_CONFIG_ERR_OPEN_FILE;
	}

	char line[512] = { 0 };
	int group_idx = 0;

	while (fgets(line, sizeof(line), fp) != NULL)
	{
		if (is_comment_or_empty(line))
		{
			continue;
		}

		if (group_idx >= MAX_GROUP_NUM)
		{
			fprintf(
				stderr,
				"[%s] Error: Too many groups in \"%s\" (max %d).\n",
				__func__,
				file_path,
				MAX_GROUP_NUM
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_COUNT;
		}

		char* cursor = line;
		for (int exp_idx = 0; exp_idx < arrangement_total_exp_num; exp_idx++)
		{
			while (*cursor != '\0' && isspace((unsigned char)*cursor))
			{
				cursor++;
			}

			if (*cursor == '\0')
			{
				fprintf(
					stderr,
					"[%s] Error: Group %d in \"%s\" has fewer than %d experiment numbers.\n",
					__func__,
					group_idx + 1,
					file_path,
					arrangement_total_exp_num
				);
				fclose(fp);
				return LOAD_EXP_STU_CONFIG_ERR_PARSE;
			}

			char* end_ptr = NULL;
			long value = strtol(cursor, &end_ptr, 10);
			if (
				end_ptr == cursor ||
				value <= 0 ||
				value > arrangement_total_exp_num
			)
			{
				fprintf(
					stderr,
					"[%s] Error: Invalid schedule value near \"%s\" in group %d of \"%s\".\n",
					__func__,
					cursor,
					group_idx + 1,
					file_path
				);
				fclose(fp);
				return LOAD_EXP_STU_CONFIG_ERR_INVALID_VALUE;
			}

			exp_schedule[group_idx][exp_idx] = (int)value;
			cursor = end_ptr;
		}

		while (*cursor != '\0' && isspace((unsigned char)*cursor))
		{
			cursor++;
		}
		if (*cursor != '\0')
		{
			fprintf(
				stderr,
				"[%s] Error: Group %d in \"%s\" has extra values after %d experiment numbers.\n",
				__func__,
				group_idx + 1,
				file_path,
				arrangement_total_exp_num
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_PARSE;
		}

		group_idx++;
	}

	fclose(fp);

	if (group_idx <= 0)
	{
		fprintf(
			stderr,
			"[%s] Error: No groups found in \"%s\".\n",
			__func__,
			file_path
		);
		return LOAD_EXP_STU_CONFIG_ERR_COUNT;
	}

	total_group_num = group_idx;
	return LOAD_EXP_STU_CONFIG_SUCCESS;
}

static LoadExpStuConfigRetVal load_holidays(const char* file_path)
{
	FILE* fp = fopen(file_path, "r");
	if (fp == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: Failed to open holiday data file \"%s\".\n",
			__func__,
			file_path
		);
		return LOAD_EXP_STU_CONFIG_ERR_OPEN_FILE;
	}

	char line[512] = { 0 };
	int holiday_idx = 0;

	while (fgets(line, sizeof(line), fp) != NULL)
	{
		if (is_comment_or_empty(line))
		{
			continue;
		}

		if (holiday_idx >= MAX_HOLIDAY_WEEKS)
		{
			fprintf(
				stderr,
				"[%s] Error: Too many holidays in \"%s\" (max %d).\n",
				__func__,
				file_path,
				MAX_HOLIDAY_WEEKS
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_COUNT;
		}

		char* sep = strchr(line, '|');
		if (sep == NULL)
		{
			fprintf(
				stderr,
				"[%s] Error: Invalid line in \"%s\": \"%s\"\n",
				__func__,
				file_path,
				line
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_PARSE;
		}

		*sep = '\0';
		trim_line(line);
		trim_line(sep + 1);

		if (line[0] == '\0' || sep[1] == '\0')
		{
			fprintf(
				stderr,
				"[%s] Error: Empty holiday name or week index in \"%s\".\n",
				__func__,
				file_path
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_PARSE;
		}

		strncpy(
			holidays[holiday_idx].holiday_name,
			line,
			sizeof(holidays[holiday_idx].holiday_name) - 1
		);
		holidays[holiday_idx].holiday_name[sizeof(holidays[holiday_idx].holiday_name) - 1] = '\0';

		int week_idx = atoi(sep + 1);
		if (week_idx < 0 || week_idx > arrangement_total_exp_num)
		{
			fprintf(
				stderr,
				"[%s] Error: Invalid week index \"%s\" for holiday \"%s\" in \"%s\".\n",
				__func__,
				sep + 1,
				line,
				file_path
			);
			fclose(fp);
			return LOAD_EXP_STU_CONFIG_ERR_INVALID_VALUE;
		}

		holidays[holiday_idx].week_idx = week_idx;
		holiday_idx++;
	}

	fclose(fp);
	total_holiday_weeks = holiday_idx;
	return LOAD_EXP_STU_CONFIG_SUCCESS;
}

LoadExpStuConfigRetVal load_exp_stu_config(void)
{
	handout_total_exp_num = 0;
	arrangement_total_exp_num = 0;
	total_stu_num = 0;
	total_group_num = 0;
	total_holiday_weeks = 0;

	LoadExpStuConfigRetVal ret = load_experiments(g_path_experiments);
	if (ret != LOAD_EXP_STU_CONFIG_SUCCESS)
	{
		return ret;
	}

	ret = load_schedule(g_path_schedule);
	if (ret != LOAD_EXP_STU_CONFIG_SUCCESS)
	{
		return ret;
	}

	ret = load_students(g_path_students);
	if (ret != LOAD_EXP_STU_CONFIG_SUCCESS)
	{
		return ret;
	}

	ret = load_holidays(g_path_holidays);
	if (ret != LOAD_EXP_STU_CONFIG_SUCCESS)
	{
		return ret;
	}

	return LOAD_EXP_STU_CONFIG_SUCCESS;
}

GetArrangementExpListRetVal get_arrangement_exp_list(const char** arrangement_exp_list)
{
	if (arrangement_exp_list == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: NULL pointer passed to get_arrangement_exp_list().\n",
			__func__
		);
		return GET_ARRANGEMENT_EXP_LIST_ERR_NULL_PTR;
	}

	int arrangement_idx = 0;
	for (int handout_idx = 0; handout_idx < handout_total_exp_num; handout_idx++)
	{
		for (int count = 0; count < exp_list[handout_idx].period; count++)
		{
			if (arrangement_idx >= arrangement_total_exp_num)
			{
				fprintf(
					stderr,
					"[%s] Error: Arrangement list overflow while building experiment list.\n",
					__func__
				);
				return GET_ARRANGEMENT_EXP_LIST_ERR_COUNT;
			}

			arrangement_exp_list[arrangement_idx] = exp_list[handout_idx].exp_name;
			arrangement_idx++;
		}
	}

	if (arrangement_idx != arrangement_total_exp_num)
	{
		fprintf(
			stderr,
			"[%s] Error: Expected %d arrangement entries, but built %d.\n",
			__func__,
			arrangement_total_exp_num,
			arrangement_idx
		);
		return GET_ARRANGEMENT_EXP_LIST_ERR_COUNT;
	}

	return GET_ARRANGEMENT_EXP_LIST_SUCCESS;
}

GetHandoutExpListRetVal get_handout_exp_list(const char** handout_exp_list)
{
	if (handout_exp_list == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: NULL pointer passed to get_handout_exp_list().\n",
			__func__
		);
		return GET_HANDOUT_EXP_LIST_ERR_NULL_PTR;
	}

	for (int idx = 0; idx < handout_total_exp_num; idx++)
	{
		handout_exp_list[idx] = exp_list[idx].exp_name;
	}

	return GET_HANDOUT_EXP_LIST_SUCCESS;
}
