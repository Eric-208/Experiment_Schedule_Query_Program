// data_processing_utils.c

#include "data_processing_utils.h"

#include <stdbool.h>			// For "are_all_chars_diff"
#include <stdlib.h>				// For malloc(), free() and strtol()
#include <limits.h>				// For "INT_MIN" and "INT_MAX"
#include <errno.h>				// For "errno"
#include <string.h>				// For strlen()

#include "program_config.h"		// For "DEFAULT_BASE" and "INT_MAX_DIGITS"
#include "program_utils.h"		// For min_3ints()
#include "get_exp_stu_config.h"	// For "total_stu_num" and "stu_list"

SafeStrToIntRetVal safe_str_to_int(int* dest_int, const char* str, size_t str_len)
{
	// Step #1: Parameter validation
	if (dest_int == NULL || str == NULL)
	{
		return SAFE_STR_TO_INT_ERR_NULL_PTR;
	}

	if (str_len <= 0 || str_len > INT_MAX_DIGITS)
	{
		return SAFE_STR_TO_INT_ERR_INVALID_PARAM;
	}

	// Step #2: Try to convert the string to integer
	char* end_ptr;
	errno = 0;

	long result = strtol(str, &end_ptr, DEFAULT_BASE);

	if (
		end_ptr == str + str_len &&
		(result >= INT_MIN && result <= INT_MAX) &&
		!(errno == ERANGE && (result == LONG_MAX || result == LONG_MIN))
		) {
		*dest_int = (int)result;
		return SAFE_STR_TO_INT_SUCCESS;
	}
	else
	{
		return SAFE_STR_TO_INT_UNSAFE_STR;
	}
}

static int charlen_utf8(const char* str, const char* end)
{
	if (!str || !end || str >= end)
	{
		return CHARLEN_UTF8_ERR_NULL_PTR;
	}

	const unsigned char* p = (const unsigned char*)str;

	if ((*p & 0x80) == 0x00)
	{
		return 1;
	}
	else if ((*p & 0xE0) == 0xC0)
	{
		if ((char*)(p + 2) > end)
		{
			return 1;
		}
		return 2;
	}
	else if ((*p & 0xF0) == 0xE0)
	{
		if ((char*)(p + 3) > end)
		{
			return 1;
		}
		return 3;
	}
	else if ((*p & 0xF8) == 0xF0)
	{
		if ((char*)(p + 4) > end)
		{
			return 1;
		}
		return 4;
	}
	else
	{
		return 1;
	}
}

static int strlen_utf8(const char* str, const char* end)
{
	if (!str || !end || str >= end)
	{
		return STRLEN_UTF8_ERR_NULL_PTR;
	}

	int count = 0;
	const unsigned char* p = (const unsigned char*)str;		// "p" is short for "Pointer"

	while (*p != '\0')
	{
		count++;
		if ((*p & 0x80) == 0x00)
		{
			p += 1;
		}
		else if ((*p & 0xE0) == 0xC0)
		{
			if ((char*)p + 1 >= end)
			{
				return 1;
			}
			p += 2;
		}
		else if ((*p & 0xF0) == 0xE0)
		{
			// A Chinese character
			if ((char*)p + 2 >= end)
			{
				return 1;
			}
			p += 3;
		}
		else if ((*p & 0xF8) == 0xF0)
		{
			if ((char*)p + 3 >= end)
			{
				return 1;
			}
			p += 4;
		}
		else
		{
			p += 1;
		}
	}

	return count;
}

static int charcmp_utf8(const char* char1, const char* char2)
{
	// Parameter validation
	if (!char1 || !char2)
	{
		return CHARCMP_UTF8_ERR_NULL_PTR;
	}

	int len1 = charlen_utf8(char1, char1 + MAX_INPUT_LEN);
	int len2 = charlen_utf8(char2, char2 + MAX_INPUT_LEN);

	if (len1 == CHARLEN_UTF8_ERR_NULL_PTR || len2 == CHARLEN_UTF8_ERR_NULL_PTR)
	{
		return CHARCMP_UTF8_ERR_NULL_PTR;
	}

	if (len1 <= 0)
	{
		len1 = 1;
	}
	if (len2 <= 0)
	{
		len2 = 1;
	}

		// Compare bytes when the UTF-8 character lengths match
	if (len1 == len2 && memcmp(char1, char2, len1) == 0)
	{
		return CHARCMP_UTF8_SAME_STR;
	}

	return CHARCMP_UTF8_DIFF_STR;
}

static int levenshtein(const char* input, const char* name)
{
	// Step 1: Parameter validation
	if (input == NULL || name == NULL)
	{
		return LEVENSHTEIN_ERR_NULL_PTR;
	}

	// Step 2: Allocate the "dp" table
	int len_input = strlen_utf8(input, input + strlen(input));
	int len_name = strlen_utf8(name, name + strlen(name));
	if (len_input == STRLEN_UTF8_ERR_NULL_PTR || len_name == STRLEN_UTF8_ERR_NULL_PTR)
	{
		return LEVENSHTEIN_ERR_NULL_PTR;
	}

	if (len_input > MAX_INPUT_LEN - 1)
	{
		len_input = MAX_INPUT_LEN - 1;
	}
	if (len_name > MAX_INPUT_LEN - 1)
	{
		len_name = MAX_INPUT_LEN - 1;
	}

	const int line_cnt = len_input + 1;		// "cnt" is short for "count"
	const int row_cnt = len_name + 1;

	int** dp = (int**)malloc(sizeof(int*) * line_cnt);	// "dp" is short for "Dynamic Programming"
	if (dp == NULL)
	{
		return LEVENSHTEIN_ERR_NULL_PTR;
	}

	for (int line = 0; line < line_cnt; line++)
	{
		dp[line] = (int*)malloc(sizeof(int) * row_cnt);
		if (dp[line] == NULL)
		{
			for (int k = 0; k < line; k++)
			{
				free(dp[k]);
			}
			free(dp);
			return LEVENSHTEIN_ERR_NULL_PTR;
		}
	}

	// Step 3: Fill the first line and the first row
    for (int line = 0; line < line_cnt; line++)
	{
        dp[line][0] = line;
    }
    for (int row = 0; row < row_cnt; row++)
	{
        dp[0][row] = row;
    }

	// Step 4: Fill the "dp" table
	const char* p_input = input;
	const char* p_name = name;
	int min_dist = 0;
	bool has_error = false;

	for (int line = 1; line < line_cnt; line++)
	{
		p_name = name;

		for (int row = 1; row < row_cnt; row++)
		{
			int cost = 1;
			int are_same_chars = charcmp_utf8(p_input, p_name);
			
			switch (are_same_chars)
			{
			// Successful situations
			case CHARCMP_UTF8_DIFF_STR:
				cost = 1;
				break;

			case CHARCMP_UTF8_SAME_STR:
				cost = 0;
				break;

			// Error
			case CHARCMP_UTF8_ERR_NULL_PTR:
				has_error = true;
				goto levenshtein_cleanup;

			default:
				break;
			}

			int replace = dp[line - 1][row - 1] + cost;
			int del = dp[line - 1][row] + 1;	// "del" is short for "delete"
			int insert = dp[line][row - 1] + 1;
			dp[line][row] = min_3ints(replace, del, insert);

			int len_name_char = charlen_utf8(p_name, p_name + MAX_INPUT_LEN);
			if (len_name_char == CHARLEN_UTF8_ERR_NULL_PTR)
			{
				has_error = true;
				goto levenshtein_cleanup;
			}
			else if (len_name_char == 0)
			{
				len_name_char = 1;
			}
			p_name += len_name_char;
		}

		int len_input_char = charlen_utf8(p_input, p_input + MAX_INPUT_LEN);
		if (len_input_char == CHARLEN_UTF8_ERR_NULL_PTR)
		{
			has_error = true;
			goto levenshtein_cleanup;
		}
		else if (len_input_char == 0)
		{
			len_input_char = 1;
		}
		p_input += len_input_char;
	}

	// Step 5: Get the minimum edit distance
	min_dist = dp[len_input][len_name];		// "dist" is short for "distance"

	// Step 6: Penalize distance-2 matches with no shared characters
	if (min_dist == 2)
	{
		bool are_all_chars_diff = true;
		p_input = input;

		for (int idx_input = 0; idx_input < len_input; idx_input++)
		{
			p_name = name;

			for (int idx_name = 0; idx_name < len_name; idx_name++)
			{
				int are_same_chars = charcmp_utf8(p_input, p_name);
				switch (are_same_chars)
				{
				// Successful situations
				case CHARCMP_UTF8_SAME_STR:
					are_all_chars_diff = false;
					goto check_same_char_finished;

				// Error
				case CHARCMP_UTF8_ERR_NULL_PTR:
					has_error = true;
					goto levenshtein_cleanup;

				default:	// Different-character situation included
					break;
				}

				int len_name_char = charlen_utf8(p_name, p_name + MAX_INPUT_LEN);
				if (len_name_char == CHARLEN_UTF8_ERR_NULL_PTR)
				{
					has_error = true;
					goto levenshtein_cleanup;
				}
				else if (len_name_char == 0)
				{
					len_name_char = 1;
				}
				p_name += len_name_char;
			}

			int len_input_char = charlen_utf8(p_input, p_input + MAX_INPUT_LEN);
			if (len_input_char == CHARLEN_UTF8_ERR_NULL_PTR)
			{
				has_error = true;
				goto levenshtein_cleanup;
			}
			else if (len_input_char == 0)
			{
				len_input_char = 1;
			}
			p_input += len_input_char;
		}

	check_same_char_finished:
		if (are_all_chars_diff)
		{
			min_dist++;
		}
	}

	// Step 7: Free the "dp" table
levenshtein_cleanup:
	for (int i = 0; i < line_cnt; i++)
	{
		free(dp[i]);
	}
	free(dp);

	if (has_error)
	{
		return LEVENSHTEIN_ERR_NULL_PTR;
	}

    return min_dist;
}

CloseStuNameList get_close_names(const char* input)
{
	CloseStuNameList list = { 0 };
	list.error = 0;

	// Parameter validation
	if (input == NULL)
	{
		list.error = 1;
		return list;
	}

	// Get the minimum edit distance
	int idx_dist1 = 0, idx_dist2 = 0;
	for (int idx = 0; idx < total_stu_num; idx++)
	{
		const char* cur_name = stu_list[idx].stu_name;	// "cur" is short for "current"
		int cur_dist = levenshtein(input, cur_name);

		if (cur_dist == LEVENSHTEIN_ERR_NULL_PTR)
		{
			list.error = 1;
			return list;
		}

		if (cur_dist == 1)
		{
			list.name_dist1[idx_dist1++] = (char*)cur_name;
		}
		else if (cur_dist == 2)
		{
			list.name_dist2[idx_dist2++] = (char*)cur_name;
		}
	}

	return list;
}
