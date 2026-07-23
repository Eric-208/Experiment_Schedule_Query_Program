// get_group_num_business.c

#include "get_group_num_business.h"

#include <stdio.h>					// For printf() and fprintf()
#include <string.h>					// For strcmp()
#include <stdlib.h>					// For exit()
#include <stdbool.h>				// For "is_from_name" and "has_non_digit"

#include "program_utils.h"			// For "g_is_interrupted"
#include "program_config.h"			// For "MAX_INPUT_LEN", "EXIT_CODE_ERR", "VIEW_DISCLAIMER" and prompts for reentering input
#include "get_exp_stu_config.h"		// For "total_group_num" and "total_stu_num"
#include "input_utils.h"
#include "print_exp_utils.h"		// For get_group_num_by_name()
#include "data_processing_utils.h"	// For safe_str_to_int() and get_close_names()

int get_group_num(int* group_num, char* stu_name, PrintExpScheduleRetVal print_ret)
{
	// Parameter validation
	if (stu_name == NULL)
	{
		fprintf(
			stderr,
			"[%s] Error: NULL pointer passed to get_group_num().\n",
			__func__
		);
		exit(EXIT_CODE_ERR);
	}

	while (1)
	{
		// Initialization: Set default value before going into the switch branches
		char input[MAX_INPUT_LEN] = { 0 };
		bool is_from_name = false;

		// Step 1: Get the input
		InputRetVal input_ret = input_trim_parse(input, MAX_INPUT_LEN);

		switch (input_ret)
		{
		// Successful situations
		case INPUT_SAFE_NUM:
			break;

		case INPUT_SAFE_STR:
			is_from_name = true;
			break;

		case INPUT_EMPTY_STR:
			return INPUT_VIEW_DISCLAIMER;

		case INPUT_SIGINT:
			fprintf(stderr, "%s", PROMPT_EXIT_SIGINT);
			exit(EXIT_CODE_SIGINT);

		// Unsafe string state returned
		case INPUT_EXCEEDS_INPUT_LEN:
		case INPUT_EXCEEDS_STR_LEN:
			fprintf(stderr, "%s", PROMPT_STUDENT_NOT_FOUND);
			fprintf(
				stderr, 
				PROMPT_INPUT_TOO_LONG, 
				(MAX_STR_LEN - 2) / 3, 
				total_group_num
			);
			goto check_input_finished;

		case INPUT_ALL_SPACES:
			fprintf(stderr, "%s", PROMPT_INPUT_ONLY_SPACES);
			goto check_input_finished;

		case INPUT_HAS_NON_PRINTABLES:
			fprintf(
				stderr, 
				"%s"
				"%s", 
				PROMPT_STUDENT_NOT_FOUND, 
				PROMPT_INPUT_HAS_NON_PRINTABLES
			);
			goto check_input_finished;

		case INPUT_LESS_THAN_INT_MIN:
		case INPUT_GREATER_THAN_INT_MAX:
			fprintf(
				stderr,
				PROMPT_GROUP_NUM_INVALID,
				total_group_num
			);
			goto check_input_finished;

		// Errors from input_str()
		case INPUT_ERR_NULL_PTR:
			fprintf(
				stderr,
				"[%s] Error: NULL pointer passed to input_str().\n",
				__func__
			);
			exit(EXIT_CODE_ERR);

		case INPUT_ERR_INVALID_PARAM:
			fprintf(
				stderr,
				"[%s] Error: Invalid parameter passed to input_str().\n",
				__func__
			);
			exit(EXIT_CODE_ERR);

		case INPUT_ERR_FGETS_FAILED:
			if (g_is_interrupted != 0)
			{
				fprintf(stderr, "%s", PROMPT_EXIT_SIGINT);
				exit(EXIT_CODE_SIGINT);
			}
			else
			{
				fprintf(
					stderr, 
					"%s"
					"%s", 
					PROMPT_STUDENT_NOT_FOUND, 
					PROMPT_INPUT_HAS_NON_PRINTABLES
				);
			}
			goto check_input_finished;

		default:
			if (input_ret == INPUT_UNKNOWN)
			{
				fprintf(
					stderr,
					"[%s] Error: Unknown return value from input_str().\n",
					__func__
				);
				exit(EXIT_CODE_ERR);
			}
			else
			{
				fprintf(
					stderr,
					"[%s] Error: Unhandled enum value (%d) for input_str().\n"
					"Please check the enum definition and the switch statement.\n",
					__func__,
					input_ret
				);
				exit(EXIT_CODE_ERR);
			}
		}

		// String entered, get group number by name
		if (is_from_name)
		{
			GetNumByNameRetVal get_num_ret = get_group_num_by_name(group_num, input, stu_list, total_stu_num);

			switch (get_num_ret)
			{
			// Normal situations
			case GET_NUM_BY_NAME_SUCCESS:
				memmove(stu_name, input, MAX_STR_LEN - 1);
				stu_name[MAX_STR_LEN - 1] = '\0';
				return GET_GROUP_NUM_SUCCESS;

			case GET_NUM_BY_NAME_NOT_FOUND:
				if (print_ret == PRINT_EXP_SCHEDULE_SUCCESS && (input[0] == 'Y' || input[0] == 'y'))
				{
					return GET_GROUP_NUM_NEEDS_EXPORT;
				}
				else
				{
					fprintf(stderr, "%s", PROMPT_STUDENT_NOT_FOUND);

					CloseStuNameList list = get_close_names(input);
					if (list.error == 1)
					{
						fprintf(
							stderr,
							"[%s] Error: Error occurred in get_close_names().\n",
							__func__
						);
					}

					bool is_list1_empty = list.name_dist1[0] == NULL ? true : false;
					bool is_list2_empty = list.name_dist2[0] == NULL ? true : false;
					if (!is_list1_empty || !is_list2_empty)
					{
						printf("你是要输入 ");

						int idx = 0;
						while (idx < total_stu_num && list.name_dist1[idx] != NULL)
						{
							printf("“%s”", list.name_dist1[idx]);
							if (idx < total_stu_num - 1 && list.name_dist1[idx + 1] != NULL)
							{
								printf(" / ");
							}
							idx++;
						}

						if (list.name_dist2[0] != NULL)
						{
							idx = 0;
							if (!is_list1_empty)
							{
								printf(" / ");
							}

							while (idx < total_stu_num && list.name_dist2[idx] != NULL)
							{
								printf("“%s”", list.name_dist2[idx]);
								if (idx < total_stu_num - 1 && list.name_dist2[idx + 1] != NULL)
								{
									printf(" / ");
								}
								idx++;
							}
						}

						printf(" 吗？\n");
					}
				}
				goto check_input_finished;

			// Errors from get_num_by_name()
			case GET_NUM_BY_NAME_NULL_PTR:
				fprintf(
					stderr,
					"[%s] Error: NULL pointer encountered in get_num_by_name().\n",
					__func__
				);
				exit(EXIT_CODE_ERR);

			default:
				if (get_num_ret == GET_NUM_BY_NAME_UNKNOWN)
				{
					fprintf(
						stderr,
						"[%s] Error: Unknown status returned from get_num_by_name().\n",
						__func__
					);
					exit(EXIT_CODE_ERR);
				}
				else
				{
					fprintf(
						stderr,
						"[%s] Error: Unhandled enum value (%d) for get_num_by_name().\n"
						"Please check the enum definition and the switch statement.\n",
						__func__,
						get_num_ret
					);
					exit(EXIT_CODE_ERR);
				}
			}
		}

		// Number entered, convert string to number
		else
		{
			int* strtoi_result = group_num;
			SafeStrToIntRetVal strtoi_ret = safe_str_to_int(strtoi_result, input, strlen(input));
			switch (strtoi_ret)
			{
			// Successful situation
			case SAFE_STR_TO_INT_SUCCESS:
				if (*strtoi_result == INPUT_NORMAL_EXIT)
				{
					return INPUT_NORMAL_EXIT;
				}
				else if (*strtoi_result < 0 || *strtoi_result > total_group_num)
				{
					fprintf(
						stderr, 
						PROMPT_GROUP_NUM_INVALID, 
						total_group_num
					);
				}
				else
				{
					group_num[0] = *strtoi_result;
					return GET_GROUP_NUM_SUCCESS;
				}
				goto check_input_finished;

			// Errors from safe_str_to_int()
			case SAFE_STR_TO_INT_ERR_NULL_PTR:
				fprintf(
					stderr,
					"[%s] Error: NULL pointer passed to safe_str_to_int().\n",
					__func__
				);
				exit(EXIT_CODE_ERR);

			case SAFE_STR_TO_INT_ERR_INVALID_PARAM:
				fprintf(
					stderr, 
					"[%s] Error: Invalid string length passed to safe_str_to_int().\n", 
					__func__
				);
				exit(EXIT_CODE_ERR);

			case SAFE_STR_TO_INT_UNSAFE_STR:
				fprintf(
					stderr,
					"[%s] Error: Unsafe string passed to safe_str_to_int().\n",
					__func__
				);
				exit(EXIT_CODE_ERR);

			default:
				if (strtoi_ret == SAFE_STR_TO_INT_UNKNOWN)
				{
					fprintf(
						stderr,
						"[%s] Error: Unknown error occurred in safe_str_to_int().\n",
						__func__
					);
					exit(EXIT_CODE_ERR);
				}
				else
				{
					fprintf(
						stderr, 
						"[%s] Error: Unhandled enum value (%d) for safe_str_to_int().\n"
						"Please check the enum definition and the switch statement.\n", 
						__func__, 
						strtoi_ret
					);
					exit(EXIT_CODE_ERR);
				}
			}
		}

		check_input_finished:
		{
			if (g_is_interrupted == 0)
			{
				printf("%s", PROMPT_REINPUT);
				fflush(stdout);
				continue;
			}
			else
			{
				fprintf(stderr, "%s", PROMPT_EXIT_SIGINT);
				exit(EXIT_CODE_SIGINT);
			}
		}
	}
}
