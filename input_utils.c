// input_utils.c

#include "input_utils.h"

#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>				// For isspace()
#include <string.h>				// For strlen()

#include "program_config.h"		// For "MAX_STR_LEN" and "PROMPT_EXIT_SIGINT"
#include "program_utils.h"		// For "g_is_interrupted"

void convert_fullwidth_digits_to_halfwidth(char* dest_str)
{
	if (dest_str == NULL)
	{
		return;
	}

	size_t read_idx = 0;
	size_t write_idx = 0;

	while (dest_str[read_idx] != '\0')
	{
		unsigned char c0 = (unsigned char)dest_str[read_idx];

		// UTF-8 full-width digits: EF BC 90 ~ EF BC 99 ("０" ~ "９")
		if (
			c0 == 0xEF &&
			(unsigned char)dest_str[read_idx + 1] == 0xBC &&
			(unsigned char)dest_str[read_idx + 2] >= 0x90 &&
			(unsigned char)dest_str[read_idx + 2] <= 0x99
		)
		{
			dest_str[write_idx++] = (char)('0' + (dest_str[read_idx + 2] - 0x90));
			read_idx += 3;
			continue;
		}

		dest_str[write_idx++] = dest_str[read_idx++];
	}

	dest_str[write_idx] = '\0';
}

void clear_buffer(void)		// For stdin only
{
	if (feof(stdin) || ferror(stdin))
	{
		clearerr(stdin);
		return;
	}

	int temp;
	while ((temp = getchar()) != '\n' && temp != EOF);

	clearerr(stdin);
}

InputRetVal input_trim_parse(char* dest_str, int dest_str_len)
{
	// Step 1.1: Parameter validation
	if (dest_str == NULL)
	{
		return INPUT_ERR_NULL_PTR;
	}

	if (dest_str_len <= 1)
	{
		return INPUT_ERR_INVALID_PARAM;
	}

	// Step 1.2: Initialize dest_str to empty (avoid garbage data)
	dest_str[0] = '\0';

	// Step 1.3: Read string via fgets (safe for buffer overflow)
	char* fgets_ret = fgets(dest_str, dest_str_len, stdin);

	// Handle Ctrl+C
	if (g_is_interrupted != 0)
	{
		fprintf(stderr, PROMPT_EXIT_SIGINT);
		return INPUT_SIGINT;
	}

	// Handle fgets failure
	if (fgets_ret == NULL)
	{
		clearerr(stdin);
		return INPUT_ERR_FGETS_FAILED;
	}


	// Step 1.4: Check if empty (only if the first character is '\n') or exceeding maximum length
	size_t original_len = strlen(dest_str);
	if (original_len == (size_t)dest_str_len - 1 && dest_str[original_len - 1] != '\n')
	{
		clear_buffer();
	}
	else if (original_len > 0 && dest_str[original_len - 1] == '\n')
	{
		dest_str[--original_len] = '\0';
	}

	if (original_len == 0)
	{
		return INPUT_EMPTY_STR;
	}

	// Step 1.5: Check if having non-printables
	bool has_non_printables = false;
	for (size_t i = 0; i < original_len; i++)
	{
		unsigned char ch = (unsigned char)dest_str[i];

		if (ch == '\n' || ch == '\r')
		{
			continue;
		}

		if (0xE0 <= ch && ch <= 0xEF)
		{
			if (i + 2 >= original_len)
			{
				has_non_printables = true;
				break;
			}
			i += 2;
			continue;
		}

		if (ch > 0x7F)
		{
			continue;
		}

		if (!isprint((unsigned char)ch))
		{
			has_non_printables = true;
			break;
		}
	}

	if (has_non_printables)
	{
		return INPUT_HAS_NON_PRINTABLES;
	}

	// Step 1.6: Check if all spaces
	bool is_all_spaces = true;
	for (size_t i = 0; i < original_len; i++)
	{
		if (!isspace((unsigned char)dest_str[i]))
		{
			is_all_spaces = false;
			break;
		}
	}

	if (is_all_spaces)
	{
		return INPUT_ALL_SPACES;
	}

	// Step 1.7: Convert full-width numbers to half-width ones
	convert_fullwidth_digits_to_halfwidth(dest_str);
	original_len = strlen(dest_str);

	// Step 2.1: Trim leading/trailing spaces
	int start = 0;
	int end = (int)(original_len - 1);
	while (isspace((unsigned char)dest_str[start]))
	{
		start++;
	}
	while (isspace((unsigned char)dest_str[end]))
	{
		end--;
	}
	if (start > end)
	{
		return INPUT_ALL_SPACES;
	}

	// Step 2.2: Check for "+" & "-" & Trim leading "+" if exists
	bool is_num = true;
	int check_str_start =
		(dest_str[start] == '+' || dest_str[start] == '-') ?
		start + 1 :
		start;

	for (; check_str_start <= end; check_str_start++)
	{
		if (!isdigit((unsigned char)dest_str[check_str_start]))
		{
			is_num = false;
			break;
		}
	}

	if (is_num && dest_str[start] == '+')
	{
		start++;
	}

	// Step 2.3: Trimming finished, copy trimmed string
	size_t trimmed_len = end - start + 1;
	if (trimmed_len <= 0)
	{
		return INPUT_UNKNOWN;
	}
	if (trimmed_len >= MAX_INPUT_LEN - 2)
	{
		return INPUT_EXCEEDS_INPUT_LEN;
	}
	if (trimmed_len < original_len)
	{
		memmove(dest_str, dest_str + start, trimmed_len);
		dest_str[trimmed_len] = '\0';
	}

	// Then check the trimmed-space string
	// Step 2.5 (For a string)
	if (!is_num)
	{
		if (trimmed_len > MAX_STR_LEN_FOR_LEVENSHTEIN - 2)
		{
			return INPUT_EXCEEDS_STR_LEN;
		}
		if (trimmed_len > 0)
		{
			return INPUT_SAFE_STR;
		}
		else if (trimmed_len == 0)
		{
			return INPUT_EMPTY_STR;
		}
		else
		{
			return INPUT_UNKNOWN;
		}
	}

	// Step 2.6 (For a number): Check if the number string is greater than INT_MAX or less than INT_MIN
	if (dest_str[0] == '-')
	{
		if (strlen(dest_str) < strlen(CONST_INT_MIN_STR))
		{
			return INPUT_SAFE_NUM;
		}
		else if (strlen(dest_str) > strlen(CONST_INT_MIN_STR))
		{
			return INPUT_LESS_THAN_INT_MIN;
		}
		else
		{
			return
				(strcmp(dest_str, CONST_INT_MIN_STR)) ?
				INPUT_LESS_THAN_INT_MIN :
				INPUT_SAFE_NUM;
		}
	}
	else
	{
		if (strlen(dest_str) < strlen(CONST_INT_MAX_STR))
		{
			return INPUT_SAFE_NUM;
		}
		else if (strlen(dest_str) > strlen(CONST_INT_MAX_STR))
		{
			return INPUT_GREATER_THAN_INT_MAX;
		}
		else
		{
			return
				(strcmp(dest_str, CONST_INT_MAX_STR) > 0) ?
				INPUT_GREATER_THAN_INT_MAX :
				INPUT_SAFE_NUM;
		}
	}
}
