#pragma once
#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

void clear_buffer(void);

#define CONST_INT_MIN_STR "-2147483648"
#define CONST_INT_MAX_STR "2147483647"

typedef enum InputTrimParseReturnValues {
	// Default value
	INPUT_UNKNOWN = -99, 

	// Successful situations
	INPUT_SAFE_NUM = 0, 
	INPUT_SAFE_STR = 1, 
	INPUT_EMPTY_STR = 2, 
	INPUT_SIGINT = 3, 

	// Errors
	INPUT_ERR_NULL_PTR = -1, 
	INPUT_ERR_INVALID_PARAM = -2, 
	INPUT_ERR_FGETS_FAILED = -3, 

	// Unsafe string entered (but only return state instead of validate string itself) 
	INPUT_ALL_SPACES = -4, 
	INPUT_EXCEEDS_INPUT_LEN = -5, 
	INPUT_EXCEEDS_STR_LEN = -6, 
	INPUT_HAS_NON_PRINTABLES = -7, 
	INPUT_LESS_THAN_INT_MIN = -8, 
	INPUT_GREATER_THAN_INT_MAX = -9, 
} InputRetVal;

InputRetVal input_trim_parse(char* dest_str, int dest_str_len);

void convert_fullwidth_digits_to_halfwidth(char* dest_str);

#endif	// INPUT_UTILS_H
