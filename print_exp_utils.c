// print_exp_utils.c

#include "print_exp_utils.h"

#include <stdio.h>					// For printf(), fprintf() and "stderr"
#include <stdlib.h>					// For exit()
#include <string.h>					// For strlen(), strcmp(), strncpy() and memmove()
#include <limits.h>					// For "INT_MAX"
#include <stdbool.h>				// For "is_holiday" and "is_from_stu"

#include "program_config.h"			// For "VERSION_NUM", "DISCLAIMER" and "DIVIDING_LINE"
#include "get_exp_stu_config.h"		// For "exp_list" and "exp_schedule"
#include "program_utils.h"			// For delay_ms() and "DEFAULT_DELAY_MS_PRINTING_EXPS"

typedef struct ScheduleRowData {
	bool is_holiday;
	int week_display;
	const char* holiday_name;
	const char* exp_name;
	int handout_exp_num;
	int arrangement_exp_num;
} ScheduleRowData;

typedef struct ScheduleRowContext {
	int group_num;
	const char** arrangement_exp_list;
	const char** handout_exp_list;
	int exp_idx;
	int week_idx;
} ScheduleRowContext;

typedef enum ScheduleRowReturnValues {
	// Default value
	SCHEDULE_ROW_UNKNOWN = -99,

	// Successful situations
	SCHEDULE_ROW_SUCCESS = 0,
	SCHEDULE_ROW_FINISHED = 1,

	// Errors
	SCHEDULE_ROW_ERR_NULL_PTR = -1,
	SCHEDULE_ROW_ERR_GET_HANDOUT_EXP_NUM_FAILED = -2,
	SCHEDULE_ROW_ERR_INVALID_HANDOUT_EXP_NUM = -3,
	SCHEDULE_ROW_ERR_INVALID_ARRANGEMENT_EXP_NUM = -4,
} ScheduleRowRetVal;

static int get_handout_exp_num(const char* exp_name, const char** handout_exp_list)
{
	if (exp_name == NULL || handout_exp_list == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: NULL pointer passed to get_handout_exp_num().\n",
			__func__
		);
		exit(EXIT_CODE_ERR);
	}

	for (int exp_idx = 0; exp_idx < handout_total_exp_num; exp_idx++)
	{
		if (strcmp(handout_exp_list[exp_idx], exp_name) == 0)
		{
			return exp_idx + 1;
		}
	}

	return GET_HANDOUT_EXP_NUM_FAILED;
}

static void init_schedule_row_context(
	ScheduleRowContext* ctx,
	int group_num,
	const char** arrangement_exp_list,
	const char** handout_exp_list
)
{
	ctx->group_num = group_num;
	ctx->arrangement_exp_list = arrangement_exp_list;
	ctx->handout_exp_list = handout_exp_list;
	ctx->exp_idx = 0;
	ctx->week_idx = 0;
}

static ScheduleRowRetVal get_next_schedule_row(
	ScheduleRowContext* ctx,
	ScheduleRowData* row_data
)
{
	if (ctx == NULL || row_data == NULL)
	{
		return SCHEDULE_ROW_ERR_NULL_PTR;
	}

	if (ctx->week_idx > arrangement_total_exp_num)
	{
		return SCHEDULE_ROW_FINISHED;
	}

	row_data->week_display = ctx->week_idx + 1;
	row_data->is_holiday = false;
	row_data->holiday_name = NULL;
	row_data->exp_name = NULL;
	row_data->handout_exp_num = 0;
	row_data->arrangement_exp_num = 0;

	for (int holiday_idx = 0; holiday_idx < total_holiday_weeks; holiday_idx++)
	{
		if (holidays[holiday_idx].week_idx == ctx->week_idx)
		{
			row_data->is_holiday = true;
			row_data->holiday_name = holidays[holiday_idx].holiday_name;

			ctx->exp_idx++;
			if (row_data->is_holiday || ctx->week_idx == 1)
			{
				ctx->exp_idx--;
			}
			ctx->week_idx++;
			return SCHEDULE_ROW_SUCCESS;
		}
	}

	const char* exp_name = ctx->arrangement_exp_list[
		exp_schedule[ctx->group_num - 1][ctx->exp_idx] - 1
	];
	if (exp_name == NULL)
	{
		return SCHEDULE_ROW_ERR_NULL_PTR;
	}

	const int handout_exp_num = get_handout_exp_num(exp_name, ctx->handout_exp_list);
	if (handout_exp_num == GET_HANDOUT_EXP_NUM_FAILED)
	{
		return SCHEDULE_ROW_ERR_GET_HANDOUT_EXP_NUM_FAILED;
	}
	else if (handout_exp_num <= 0 || handout_exp_num > handout_total_exp_num)
	{
		return SCHEDULE_ROW_ERR_INVALID_HANDOUT_EXP_NUM;
	}

	const int arrangement_exp_num = exp_schedule[ctx->group_num - 1][ctx->exp_idx];
	if (arrangement_exp_num <= 0 || arrangement_exp_num > arrangement_total_exp_num)
	{
		return SCHEDULE_ROW_ERR_INVALID_ARRANGEMENT_EXP_NUM;
	}

	row_data->exp_name = exp_name;
	row_data->handout_exp_num = handout_exp_num;
	row_data->arrangement_exp_num = arrangement_exp_num;

	ctx->exp_idx++;
	if (ctx->week_idx == 1)
	{
		ctx->exp_idx--;
	}
	ctx->week_idx++;

	return SCHEDULE_ROW_SUCCESS;
}

static PrintExpScheduleRetVal map_schedule_row_error(ScheduleRowRetVal row_ret)
{
	switch (row_ret)
	{
	case SCHEDULE_ROW_ERR_NULL_PTR:
		return PRINT_EXP_SCHEDULE_ERR_NULL_PTR;

	case SCHEDULE_ROW_ERR_GET_HANDOUT_EXP_NUM_FAILED:
		return PRINT_EXP_SCHEDULE_ERR_GET_HANDOUT_EXP_NUM_FAILED;

	case SCHEDULE_ROW_ERR_INVALID_HANDOUT_EXP_NUM:
		return PRINT_EXP_SCHEDULE_ERR_INVALID_HANDOUT_EXP_NUM;

	case SCHEDULE_ROW_ERR_INVALID_ARRANGEMENT_EXP_NUM:
		return PRINT_EXP_SCHEDULE_ERR_INVALID_ARRANGEMENT_EXP_NUM;

	default:
		return PRINT_EXP_SCHEDULE_UNKNOWN;
	}
}

static ExportExpHtmlRetVal map_schedule_row_error_to_export(ScheduleRowRetVal row_ret)
{
	switch (row_ret)
	{
	case SCHEDULE_ROW_ERR_NULL_PTR:
		return EXPORT_EXP_HTML_ERR_NULL_PTR;

	case SCHEDULE_ROW_ERR_GET_HANDOUT_EXP_NUM_FAILED:
		return EXPORT_EXP_HTML_ERR_GET_HANDOUT_EXP_NUM_FAILED;

	case SCHEDULE_ROW_ERR_INVALID_HANDOUT_EXP_NUM:
		return EXPORT_EXP_HTML_ERR_INVALID_HANDOUT_EXP_NUM;

	case SCHEDULE_ROW_ERR_INVALID_ARRANGEMENT_EXP_NUM:
		return EXPORT_EXP_HTML_ERR_INVALID_ARRANGEMENT_EXP_NUM;

	default:
		return EXPORT_EXP_HTML_UNKNOWN;
	}
}

static int html_escape(const char* src, char* dest, size_t dest_size)
{
	if (src == NULL || dest == NULL || dest_size == 0)
	{
		return -1;
	}

	size_t dest_idx = 0;
	for (size_t src_idx = 0; src[src_idx] != '\0'; src_idx++)
	{
		const char* replacement = NULL;
		char single_char[2] = { src[src_idx], '\0' };

		switch (src[src_idx])
		{
		case '&':
			replacement = "&amp;";
			break;

		case '<':
			replacement = "&lt;";
			break;

		case '>':
			replacement = "&gt;";
			break;

		case '"':
			replacement = "&quot;";
			break;

		case '\'':
			replacement = "&#39;";
			break;

		default:
			replacement = single_char;
			break;
		}

		size_t replacement_len = strlen(replacement);
		if (dest_idx + replacement_len >= dest_size)
		{
			return -1;
		}

		memcpy(dest + dest_idx, replacement, replacement_len);
		dest_idx += replacement_len;
	}

	dest[dest_idx] = '\0';
	return (int)dest_idx;
}

static int fprintf_html_escaped(FILE* fp, const char* text)
{
	char escaped[MAX_EXP_NAME_LEN * 6] = { 0 };

	if (html_escape(text, escaped, sizeof(escaped)) < 0)
	{
		fprintf(
			stderr,
			"[%s] Error: Failed to escape HTML text.\n",
			__func__
		);
		return -1;
	}

	return fprintf(fp, "%s", escaped);
}

int get_display_width(const char* str)
{
	if (str == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: NULL string pointer passed to get_display_width().\n"
			"The width will be set to default value (%d).\n",
			__func__,
			MAX_EXP_NAME_LEN - 1
		);
		return MAX_EXP_NAME_LEN - 1;
	}

	int width = 0;
	while (*str != '\0')
	{
		unsigned char c = (unsigned char)*str;

		if ((c & 0xE0) == 0xC0)
		{
			width += 2;
			str += 2;
		}
		else if ((c & 0xF0) == 0xE0)
		{
			width += 2;
			str += 3;
		}
		else if ((c & 0xF8) == 0xF0)
		{
			width += 2;
			str += 4;
		}
		else if (c < 0x80)
		{
			width += 1;
			str += 1;
		}
		else
		{
			str++;
		}
	}

	return width;
}

int get_max_width(const char** handout_exp_list)
{
	int max_width = 0;
	long max_allowed_width =
		INT_MAX > MAX_EXP_NAME_LEN ?
		INT_MAX :
		MAX_EXP_NAME_LEN;

	for (int idx = 0; idx < handout_total_exp_num; idx++)
	{
		int width = get_display_width(handout_exp_list[idx]);
		if (width < 0)
		{
			fprintf(
				stderr,
				"[%s] Error: Experiment name at index %d has negative length.\n",
				__func__,
				idx
			);
			continue;
		}
		else if (width == 0)
		{
			fprintf(
				stderr,
				"[%s] Warning: Experiment name at index %d is empty.\n",
				__func__,
				idx
			);
			continue;
		}

		else if ((long)width > max_allowed_width)
		{
			fprintf(
				stderr,
				"[%s] Warning: Experiment name at index %d has length %d, which exceeds the maximum allowed length (%ld).\n",
				__func__,
				idx,
				width,
				max_allowed_width
			);
			return max_allowed_width;
		}

		if (width > max_width)
		{
			max_width = width;
		}
	}

	if (max_width <= 0)
	{
		fprintf(
			stderr,
			"[%s] Error: The lengths of all experiment names are negative or 0.\n"
			"The maximum length will be set to the allowed maximum length (%ld).\n",
			__func__,
			max_allowed_width
		);
		return max_allowed_width;
	}

	return max_width;
}

GetNumByNameRetVal get_group_num_by_name(
	int* dest_group_num,
	const char* target_name,
	const StuInfo* student_list,
	const int student_list_len
) {
	// Validate input parameters
	if (dest_group_num == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: Destination group number pointer is NULL!\n",
			__func__
		);
		return GET_NUM_BY_NAME_NULL_PTR;
	}
	if (target_name == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: Target name pointer is NULL!\n",
			__func__
		);
		return GET_NUM_BY_NAME_NULL_PTR;
	}
	if (student_list == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: Student list pointer is NULL!\n",
			__func__
		);
		return GET_NUM_BY_NAME_NULL_PTR;
	}

	// Search for the target name in the student list
	for (int i = 0; i < student_list_len; i++)
	{
		if (strcmp(student_list[i].stu_name, target_name) == 0)
		{
			*dest_group_num = student_list[i].group_num;
			return GET_NUM_BY_NAME_SUCCESS;
		}
	}

	return GET_NUM_BY_NAME_NOT_FOUND;
}

static const char** get_group_member_by_group_num(int group_num)
{
	if (group_num <= 0 || group_num > total_group_num)
	{
		fprintf(
			stderr,
			"[%s] Error: Invalid group number %d passed to get_group_member_by_group_num().\n"
			"This should not happen if input validation is correct.\n",
			__func__,
			group_num
		);
		return NULL;
	}

	static const char* member_list[MAX_GROUP_MEMBERS] = { 0 };
	int list_idx = 0;
	for (int stu_idx = 0; stu_idx < total_stu_num; stu_idx++)
	{
		if (stu_list[stu_idx].group_num == group_num)
		{
			member_list[list_idx] = stu_list[stu_idx].stu_name;
			list_idx++;
		}

		if (list_idx >= MAX_GROUP_MEMBERS)
		{
			break;
		}
	}


	for (; list_idx < MAX_GROUP_MEMBERS; list_idx++)
	{
		member_list[list_idx] = NULL;
	}

	return member_list;
}

PrintExpScheduleRetVal print_exp_schedule(
	const char** arrangement_exp_list,
	const char** handout_exp_list,
	int group_num,
	const char* stu_name,
	int max_width
) {
	if (arrangement_exp_list == NULL || handout_exp_list == NULL || stu_name == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: NULL pointer passed to print_exp_schedule().\n",
			__func__
		);
		return PRINT_EXP_SCHEDULE_ERR_NULL_PTR;
	}

	if (
		group_num <= 0 || group_num > total_group_num ||
		max_width <= 0 || max_width > INT_MAX
	) {
		return PRINT_EXP_SCHEDULE_ERR_INVALID_PARAM;
	}

	const char** member_list = get_group_member_by_group_num(group_num);
	if (member_list == NULL || member_list[0] == NULL || member_list[1] == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: get_group_member_by_group_num() returned invalid student name list.\n",
			__func__
		);
		return PRINT_EXP_SCHEDULE_ERR_INVALID_MEMBER_LIST;
	}

	// Print header
	delay_ms(DEFAULT_DELAY_MS_PRINTING_EXPS);

	bool is_from_stu = false;
	if (strlen(stu_name) > 0)
	{
		is_from_stu = true;
	}

	if (is_from_stu)
	{
		printf("\n你的实验安排如下（第%d组，", group_num);

		const char* other_member_list[MAX_GROUP_MEMBERS] = { 0 };
		int idx = 0;
		for (int i = 0; i < MAX_GROUP_MEMBERS; i++)
		{
			if (member_list[i] != NULL && strcmp(member_list[i], stu_name) != 0)
			{
				if (idx < MAX_GROUP_MEMBERS)
				{
					other_member_list[idx++] = member_list[i];
				}
			}
		}

		if (other_member_list[1] == NULL)
		{
			printf("搭档：%s", other_member_list[0]);
		}
		else
		{
			printf("搭档：%s和%s", other_member_list[0], other_member_list[1]);
		}

		printf("）\n");
	}
	else
	{
		printf("\n你的实验安排如下（组员：");
		if (member_list[2] == NULL)
		{
			printf("%s和%s", member_list[0], member_list[1]);
		}
		else
		{
			printf("%s、%s和%s", member_list[0], member_list[1], member_list[2]);
		}
		printf("）\n");
	}

	delay_ms(DEFAULT_DELAY_MS_PRINTING_EXPS);

	// Print schedule
	ScheduleRowContext row_ctx = { 0 };
	ScheduleRowData row_data = { 0 };
	init_schedule_row_context(&row_ctx, group_num, arrangement_exp_list, handout_exp_list);

	while (1)
	{
		ScheduleRowRetVal row_ret = get_next_schedule_row(&row_ctx, &row_data);
		if (row_ret == SCHEDULE_ROW_FINISHED)
		{
			break;
		}
		else if (row_ret != SCHEDULE_ROW_SUCCESS)
		{
			return map_schedule_row_error(row_ret);
		}

		if (row_data.is_holiday)
		{
			printf(
				PROMPT_HOLIDAY_WEEK,
				row_data.week_display,
				row_data.week_display < 10 ? SPACE : NO_CONTENT,
				row_data.holiday_name
			);
			delay_ms(DEFAULT_DELAY_MS_PRINTING_EXPS);
		}
		else
		{
			printf(
				"第%d周%s | ",
				row_data.week_display,
				row_data.week_display < 10 ? SPACE : NO_CONTENT
			);
			printf("%s", row_data.exp_name);

			int cur_width = get_display_width(row_data.exp_name);
			int padding_num = max_width - cur_width;
			for (int i = 0; i < padding_num; i++)
			{
				printf(SPACE);
			}
			printf(row_data.handout_exp_num == 6 ? SPACE : NO_CONTENT);

			printf(
				" | 讲义序号：%-2d | 实验安排表序号：%-2d\n",
				row_data.handout_exp_num,
				row_data.arrangement_exp_num
			);
		}

		delay_ms(DEFAULT_DELAY_MS_PRINTING_EXPS);
	}

	// Print the last line
	char str_to_display[MAX_INPUT_LEN] = { 0 };
	if (!is_from_stu)
	{
		snprintf(str_to_display, sizeof(str_to_display), "第%d组的同学们", group_num);
	}
	else if (strcmp(stu_name, AUTHOR_STU_NAME) == 0)
	{
		strncpy(str_to_display, "亲爱的老己", sizeof(str_to_display) - 1);
		str_to_display[sizeof(str_to_display) - 1] = '\0';
	}
	else
	{
		strncpy(str_to_display, stu_name, sizeof(str_to_display) - 1);
		str_to_display[sizeof(str_to_display) - 1] = '\0';
	}
	printf(
		PROMPT_INCONSISTENT_EXP_NUM,
		str_to_display,
		is_from_stu ? "你" : "你们"
	);
	delay_ms(DEFAULT_DELAY_MS_PRINTING_EXPS);

	return PRINT_EXP_SCHEDULE_SUCCESS;
}

ExportExpHtmlRetVal export_exp_html(
	const char** arrangement_exp_list,
	const char** handout_exp_list,
	int group_num
) {
	// Parameter validation
	if (!arrangement_exp_list || !handout_exp_list)
	{
		fprintf(
			stderr,
			"[%s] Error: NULL pointer passed to export_exp_html().\n",
			__func__
		);
		return EXPORT_EXP_HTML_ERR_NULL_PTR;
	}

	if (group_num <= 0 || group_num > total_group_num)
	{
		return EXPORT_EXP_HTML_ERR_INVALID_PARAM;
	}

	char file_name[256] = { 0 };
	snprintf(file_name, sizeof(file_name), EXPORT_HTML_FILE_NAME_FMT, group_num);

	FILE* fp = fopen(file_name, "w");
	if (!fp)
	{
		printf("导出失败！\n");
		return EXPORT_EXP_HTML_ERR_OPEN_FILE_FAILED;
	}

	ExportExpHtmlRetVal export_ret = EXPORT_EXP_HTML_SUCCESS;

	// Start exporting
	fprintf(fp, "<html>\n");
	fprintf(fp, "<body>\n");

	// Print the header
	fprintf(fp, "<center><h2>第%d组 光学回忆纪念册</h2></center>\n", group_num);

	// Print the content
	fprintf(fp, "<font size=\"2\" color=\"#333333\">");
	fprintf(fp, "<table border=\"1\" align=\"center\">\n");

	fprintf(fp, "<tr>\n");
	fprintf(fp, "<th>周次</th>\n");
	fprintf(fp, "<th>实验名称</th>\n");
	fprintf(fp, "<th>讲义序号</th>\n");
	fprintf(fp, "<th>实验安排表序号</th>\n");
	fprintf(fp, "</tr>\n");

	ScheduleRowContext row_ctx = { 0 };
	ScheduleRowData row_data = { 0 };
	init_schedule_row_context(&row_ctx, group_num, arrangement_exp_list, handout_exp_list);

	while (1)
	{
		ScheduleRowRetVal row_ret = get_next_schedule_row(&row_ctx, &row_data);
		if (row_ret == SCHEDULE_ROW_FINISHED)
		{
			break;
		}
		else if (row_ret != SCHEDULE_ROW_SUCCESS)
		{
			export_ret = map_schedule_row_error_to_export(row_ret);
			goto export_cleanup;
		}

		fprintf(fp, "<tr>\n");
		if (row_data.is_holiday)
		{
			fprintf(fp, "<td>第%d周</td>\n", row_data.week_display);
			fprintf(fp, "<td>");
			if (fprintf_html_escaped(fp, row_data.holiday_name) < 0)
			{
				export_ret = EXPORT_EXP_HTML_ERR_NULL_PTR;
				goto export_cleanup;
			}
			fprintf(fp, "</td>\n");
			fprintf(fp, "<td></td>\n");
			fprintf(fp, "<td></td>\n");
		}
		else
		{
			fprintf(fp, "<td>第%d周</td>\n", row_data.week_display);
			fprintf(fp, "<td>");
			if (fprintf_html_escaped(fp, row_data.exp_name) < 0)
			{
				export_ret = EXPORT_EXP_HTML_ERR_NULL_PTR;
				goto export_cleanup;
			}
			fprintf(fp, "</td>\n");
			fprintf(fp, "<td>%d</td>\n", row_data.handout_exp_num);
			fprintf(fp, "<td>%d</td>\n", row_data.arrangement_exp_num);
		}
		fprintf(fp, "</tr>\n");
	}

	fprintf(fp, "</table>\n");
	fprintf(fp, "</body>\n");
	fprintf(fp, "</html>\n");

export_cleanup:
	fclose(fp);

	if (export_ret != EXPORT_EXP_HTML_SUCCESS)
	{
		remove(file_name);
	}

	return export_ret;
}
