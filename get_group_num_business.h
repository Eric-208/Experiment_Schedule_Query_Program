#pragma once
#ifndef GET_GROUP_NUM_BUSINESS_H
#define GET_GROUP_NUM_BUSINESS_H

#include "print_exp_utils.h"	// For "PrintExpScheduleRetVal" type
#include "program_config.h"		// For "INPUT_VIEW_DISCLAIMER" and "INPUT_NORMAL_EXIT"

#define GET_GROUP_NUM_SUCCESS 2
#if GET_GROUP_NUM_SUCCESS == INPUT_VIEW_DISCLAIMER ||\
	GET_GROUP_NUM_SUCCESS == INPUT_NORMAL_EXIT
#error "GET_GROUP_NUM_SUCCESS conflicts with existing input return values (INPUT_VIEW_DISCLAIMER & INPUT_NORMAL_EXIT)."
#endif

#define GET_GROUP_NUM_NEEDS_EXPORT 3
#if GET_GROUP_NUM_NEEDS_EXPORT == INPUT_VIEW_DISCLAIMER ||\
	GET_GROUP_NUM_NEEDS_EXPORT == INPUT_NORMAL_EXIT
#error "GET_GROUP_NUM_NEEDS_EXPORT conflicts with existing input return values (INPUT_VIEW_DISCLAIMER & INPUT_NORMAL_EXIT)."
#endif

#if GET_GROUP_NUM_SUCCESS == GET_GROUP_NUM_NEEDS_EXPORT
#error "GET_GROUP_NUM_SUCCESS and GET_GROUP_NUM_NEEDS_EXPORT cannot have the same value."
#endif

int get_group_num( 
	int* group_num, 
	char* stu_name, 
	PrintExpScheduleRetVal print_ret 
);

#endif	// GET_GROUP_NUM_BUSINESS_H
