// business_logic.c

#include "business_logic.h"			// For "DEFAULT_COVER_LEN"

#include <stdio.h>					// For printf(), fprintf() and "stderr"
#include <stdlib.h>					// For exit()
#include <stdbool.h>				// For "needs_export"
#include <string.h>					// For strlen()
#include <limits.h>					// For "INT_MAX"

#include "program_config.h"
#include "get_exp_stu_config.h"		// For "exp_list", "exp_schedule" and "MAX_EXP_NAME_LEN"
#include "get_group_num_business.h"	// For get_group_num()
#include "print_exp_utils.h"
#include "program_utils.h"			// For delay_ms() and "DEFAULT_DELAY_MS_PRINTING_EXPS"

void business_func(void)
{
	printf("%s", PROMPT_LOADING);
	fflush(stdout);

	// Load experiment data from external files
	LoadExpStuConfigRetVal load_ret = load_exp_stu_config();
	switch (load_ret)
	{
	case LOAD_EXP_STU_CONFIG_SUCCESS:
		break;

	case LOAD_EXP_STU_CONFIG_ERR_OPEN_FILE:
		fprintf(
			stderr,
			"[%s] Error: Failed to open a required data file. "
			"Ensure the \"%s\" folder is next to the executable, or pass --data-dir.\n",
			__func__,
			DATA_DIR
		);
		exit(EXIT_CODE_ERR);

	case LOAD_EXP_STU_CONFIG_ERR_PARSE:
	case LOAD_EXP_STU_CONFIG_ERR_COUNT:
	case LOAD_EXP_STU_CONFIG_ERR_INVALID_VALUE:
		fprintf(
			stderr,
			"[%s] Error: Invalid data file content (code %d).\n",
			__func__,
			load_ret
		);
		exit(EXIT_CODE_ERR);

	default:
		if (load_ret == LOAD_EXP_STU_CONFIG_UNKNOWN)
		{
			fprintf(
				stderr,
				"[%s] Error: An unexpected error occurred in load_exp_stu_config().\n",
				__func__
			);
			exit(EXIT_CODE_ERR);
		}
		else
		{
			fprintf(
				stderr,
				"[%s] Error: Unhandled enum value (%d) for load_exp_stu_config().\n"
				"Please check the enum definition and the switch statement.\n",
				__func__,
				load_ret
			);
			exit(EXIT_CODE_ERR);
		}
	}

	int cover_len = (int)strlen(PROMPT_LOADING);
	if (cover_len < 0 || cover_len > INT_MAX)
	{
		cover_len = DEFAULT_COVER_LEN;
		fprintf(
			stderr,
			"[%s] Error: Failed to calculate the length of the loading prompt.\n"
			"The length will be set to the default, which may cause display issues.\n",
			__func__
		);
	}

	char* arrangement_exp_list[MAX_ARRANGEMENT_EXP_NUM] = { 0 };
	GetArrangementExpListRetVal get_arrangement_ret = get_arrangement_exp_list(arrangement_exp_list);
	switch (get_arrangement_ret)
	{
	case GET_ARRANGEMENT_EXP_LIST_SUCCESS:
		break;

	case GET_ARRANGEMENT_EXP_LIST_ERR_NULL_PTR:
		fprintf(
			stderr,
			"[%s] Error: NULL pointer passed to get_arrangement_exp_list().\n",
			__func__
		);
		exit(EXIT_CODE_ERR);

	case GET_ARRANGEMENT_EXP_LIST_ERR_COUNT:
		fprintf(
			stderr,
			"[%s] Error: Failed to build arrangement experiment list.\n",
			__func__
		);
		exit(EXIT_CODE_ERR);

	default:
		if (get_arrangement_ret == GET_ARRANGEMENT_EXP_LIST_UNKNOWN)
		{
			fprintf(
				stderr,
				"[%s] Error: An unexpected error occurred in get_arrangement_exp_list().\n",
				__func__
			);
			exit(EXIT_CODE_ERR);
		}
		else
		{
			fprintf(
				stderr,
				"[%s] Error: Unhandled enum value (%d) for get_arrangement_exp_list().\n"
				"Please check the enum definition and the switch statement.\n",
				__func__,
				get_arrangement_ret
			);
			exit(EXIT_CODE_ERR);
		}
	}

	char* handout_exp_list[MAX_HANDOUT_EXP_NUM] = { 0 };
	GetHandoutExpListRetVal get_handout_ret = get_handout_exp_list(handout_exp_list);
	switch (get_handout_ret)
	{
	case GET_HANDOUT_EXP_LIST_SUCCESS:
		break;

	case GET_HANDOUT_EXP_LIST_ERR_NULL_PTR:
		fprintf(
			stderr,
			"[%s] Error: NULL pointer passed to get_handout_exp_list().\n",
			__func__
		);
		exit(EXIT_CODE_ERR);

	default:
		if (get_handout_ret == GET_HANDOUT_EXP_LIST_UNKNOWN)
		{
			fprintf(
				stderr,
				"[%s] Error: An unexpected error occurred in get_handout_exp_list().\n",
				__func__
			);
			exit(EXIT_CODE_ERR);
		}
		else
		{
			fprintf(
				stderr,
				"[%s] Error: Unhandled enum value (%d) for get_handout_exp_list().\n"
				"Please check the enum definition and the switch statement.\n",
				__func__,
				get_handout_ret
			);
			exit(EXIT_CODE_ERR);
		}
	}

	int max_len = get_max_width(handout_exp_list);

	printf("\r%*s\r", cover_len, NO_CONTENT);
	fflush(stdout);

	// Start the main loop of the program
	printf(PROMPT_WELCOME, VERSION_NUM);

	PrintExpScheduleRetVal print_ret = PRINT_EXP_SCHEDULE_UNKNOWN;
	int real_group_num = 0;
	bool needs_export = false;

	while (1)
	{
		char stu_name[MAX_STR_LEN] = { 0 };
		if (!needs_export)
		{
			printf(
				"%s%s", 
				PROMPT_BEFORE_INPUT, 
				PROMPT_INPUT_NEED_NOT_EXPORT
			);
		}
		else
		{
			printf("%s", PROMPT_INPUT_NEED_EXPORT);
		}
		fflush(stdout);

		int get_group_num_ret = get_group_num(&real_group_num, stu_name, print_ret);

		if (get_group_num_ret == INPUT_VIEW_DISCLAIMER)
		{
			needs_export = false;
			printf("\n%s\n%s\n%s\n", DIVIDING_LINE, DISCLAIMER, DIVIDING_LINE);
			continue;
		}
		else if (get_group_num_ret == GET_GROUP_NUM_NEEDS_EXPORT)
		{
			ExportExpHtmlRetVal export_ret = export_exp_html(
				arrangement_exp_list, 
				handout_exp_list, 
				real_group_num
			);
			needs_export = false;

			switch (export_ret)
			{
				// Successful situation
				case EXPORT_EXP_HTML_SUCCESS:
					printf(
						"专属小组光学回忆纪念册已经生成完毕！你可以在程序所在文件夹找到这份文档。\n"
						"用任意浏览器打开浏览，也可以打开后另存为PDF长久珍藏，留住我们一整个学期在实验室共度的一个个下午。"
						"文件名：" EXPORT_HTML_FILE_NAME_FMT "\n",
						real_group_num
					);
					continue;

				// Errors
				case EXPORT_EXP_HTML_ERR_NULL_PTR:
					fprintf(
						stderr,
						"[%s] Error: NULL pointer encountered in export_exp_html().\n",
						__func__
					);
					exit(EXIT_CODE_ERR);

				case EXPORT_EXP_HTML_ERR_INVALID_PARAM:
					fprintf(
						stderr,
						"[%s] Error: Invalid parameter passed to export_exp_html().\n",
						__func__
					);
					exit(EXIT_CODE_ERR);

				case EXPORT_EXP_HTML_ERR_GET_HANDOUT_EXP_NUM_FAILED:
					fprintf(
						stderr,
						"[%s] Error: Failed to get handout experiment number from get_handout_exp_num() in export_exp_html().\n",
						__func__
					);
					exit(EXIT_CODE_ERR);

				case EXPORT_EXP_HTML_ERR_INVALID_HANDOUT_EXP_NUM:
					fprintf(
						stderr,
						"[%s] Error: Invalid handout experiment number encountered in export_exp_html().\n",
						__func__
					);
					exit(EXIT_CODE_ERR);

				case EXPORT_EXP_HTML_ERR_INVALID_ARRANGEMENT_EXP_NUM:
					fprintf(
						stderr,
						"[%s] Error: Invalid arrangement experiment number encountered in export_exp_html().\n",
						__func__
					);
					exit(EXIT_CODE_ERR);

				case EXPORT_EXP_HTML_ERR_OPEN_FILE_FAILED:
					fprintf(
						stderr,
						"[%s] Error: Failed to open file when exporting HTML in export_exp_html().\n",
						__func__
					);
					exit(EXIT_CODE_ERR);

				default:
					if (export_ret == EXPORT_EXP_HTML_UNKNOWN)
					{
						fprintf(
							stderr,
							"[%s] Error: An unexpected error occurred in export_exp_html().\n",
							__func__
						);
						exit(EXIT_CODE_ERR);
					}
					else
					{
						fprintf(
							stderr,
							"[%s] Error: Unhandled enum value (%d) for export_exp_html().\n"
							"Please check the enum definition and the switch statement.\n",
							__func__,
							export_ret
						);
						exit(EXIT_CODE_ERR);
					}
			}
		}
		else if (get_group_num_ret == INPUT_NORMAL_EXIT)
		{
			countdown_exit(DEFAULT_EXIT_COUNTDOWN);
		}

		// Valid group index (NOT group number) got from "get_group_num()"
		else if (get_group_num_ret == GET_GROUP_NUM_SUCCESS)
		{
			printf("\n%s\n", DIVIDING_LINE);

			print_ret = print_exp_schedule( 
				arrangement_exp_list, 
				handout_exp_list, 
				real_group_num, 
				stu_name, 
				max_len
			);
			needs_export = true;

			switch (print_ret)
			{
			// Successful situation
			case PRINT_EXP_SCHEDULE_SUCCESS:
				printf("\n%s\n", DIVIDING_LINE);
				delay_ms(DEFAULT_DELAY_MS_PRINTING_EXPS);
				printf("\n是否导出为HTML文件（可进一步导出为PDF文件）？\n输入 “Y” 或 “y” 导出，输入姓名或组号继续查询实验安排。\n");
				continue;

			// Errors
			case PRINT_EXP_SCHEDULE_ERR_NULL_PTR:
				fprintf(
					stderr,
					"[%s] Error: NULL pointer passed to print_exp_schedule().\n",
					__func__
				);
				exit(EXIT_CODE_ERR);

			case PRINT_EXP_SCHEDULE_ERR_INVALID_PARAM:
				/*
				 * Invalid group number obtained from get_group_num()
				 * This branch should never be reached, unless bugs exist when checking for the range of group number
				 * Bugs may be in: 
				 * business_logic() in business_logic.c
				 * get_group_num() in get_group_num_business.c
				 */
				fprintf(
					stderr,
					"[%s] Error: Invalid group number passed to print_exp_schedule().\n",
					__func__
				);
				exit(EXIT_CODE_ERR);

			case PRINT_EXP_SCHEDULE_ERR_GET_HANDOUT_EXP_NUM_FAILED:
				fprintf(
					stderr,
					"[%s] Error: Failed to get handout experiment number from get_handout_exp_num().\n",
					__func__
				);
				exit(EXIT_CODE_ERR);

			case PRINT_EXP_SCHEDULE_ERR_INVALID_HANDOUT_EXP_NUM:
				fprintf(
					stderr,
					"[%s] Error: Invalid handout experiment number got from get_handout_exp_num().\n",
					__func__
				);
				exit(EXIT_CODE_ERR);

			case PRINT_EXP_SCHEDULE_ERR_INVALID_ARRANGEMENT_EXP_NUM:
				fprintf(
					stderr,
					"[%s] Error: Invalid arrangement experiment number got from \"exp_schedule\".\n",
					__func__
				);
				exit(EXIT_CODE_ERR);

			default:
				if (print_ret == PRINT_EXP_SCHEDULE_UNKNOWN)
				{
					fprintf(
						stderr,
						"[%s] Error: An unexpected error occurred in print_exp_schedule().\n",
						__func__
					);
					exit(EXIT_CODE_ERR);
				}
				else
				{
					fprintf(
						stderr,
						"[%s] Error: Unhandled enum value (%d) for print_exp_schedule().\n"
						"Please check the enum definition and the switch statement.\n",
						__func__,
						print_ret
					);
					exit(EXIT_CODE_ERR);
				}
			}
		}

		else
		{
			/*
			 * Invalid group number obtained from get_group_num()
			 * This branch should never be reached, unless bugs exist when checking for the range of group number
			 * Bugs may be in: get_group_num() in get_group_num_business.c
			 */
			fprintf(
				stderr, 
				"[%s] Error: Invalid group number (%d) obtained from get_group_num().\n", 
				__func__, 
				real_group_num
			);
			exit(EXIT_CODE_ERR);
		}
	}
}
