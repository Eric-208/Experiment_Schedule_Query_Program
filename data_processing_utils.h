#pragma once
#ifndef DATA_PROCESSING_UTILS_H
#define DATA_PROCESSING_UTILS_H

//#include <stddef.h>				// For "size_t"

#include "get_exp_stu_config.h"	// For "MAX_STU_NUM"

typedef enum SafeStringToIntegerReturnValues {
	// Default value
	SAFE_STR_TO_INT_UNKNOWN = -99, 

	// Successful situations
	SAFE_STR_TO_INT_SUCCESS = 0, 

	// Errors
	SAFE_STR_TO_INT_ERR_NULL_PTR = -1, 
	SAFE_STR_TO_INT_ERR_INVALID_PARAM = -2, 

	// Other unsafe situation
	SAFE_STR_TO_INT_UNSAFE_STR = -3, 

} SafeStrToIntRetVal;

SafeStrToIntRetVal safe_str_to_int(int* dest_int, const char* str, size_t str_len);

#define CHARLEN_UTF8_ERR_NULL_PTR -1
#if CHARLEN_UTF8_ERR_NULL_PTR >= 0
#error Invalid macro CHARLEN_UTF8_ERR_NULL_PTR for charlen_utf8()
#endif
static int charlen_utf8(const char* str, const char* end);

#define STRLEN_UTF8_ERR_NULL_PTR -1
#if STRLEN_UTF8_ERR_NULL_PTR >= 0
#error Invalid macro STRLEN_UTF8_ERR_NULL_PTR for strlen_utf8()
#endif
static int strlen_utf8(const char* str, const char* end);

#define CHARCMP_UTF8_SAME_STR 0
#define CHARCMP_UTF8_DIFF_STR 1
#define CHARCMP_UTF8_ERR_NULL_PTR -1
#if CHARCMP_UTF8_ERR_NULL_PTR >= 0 || \
	CHARCMP_UTF8_SAME_STR == CHARCMP_UTF8_DIFF_STR || \
	CHARCMP_UTF8_DIFF_STR == CHARCMP_UTF8_ERR_NULL_PTR || \
	CHARCMP_UTF8_ERR_NULL_PTR == CHARCMP_UTF8_SAME_STR
#error Invalid macros of strcmp_utf8()
#endif
static int charcmp_utf8(const char* char1, const char* char2);

#define LEVENSHTEIN_ERR_NULL_PTR -1
#if LEVENSHTEIN_ERR_NULL_PTR >= 0
#error Invalid macro LEVENSHTEIN_ERR_NULL_PTR
#endif
static int levenshtein(const char* input, const char* name);

typedef struct CloseStudentNameList
{
	char* name_dist1[MAX_STU_NUM];
	char* name_dist2[MAX_STU_NUM];
	int   error;
} CloseStuNameList;

CloseStuNameList get_close_names(const char* input);

#endif	// DATA_PROCESSING_UTILS_H
