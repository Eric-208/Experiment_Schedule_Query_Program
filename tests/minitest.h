#pragma once
#ifndef MINITEST_H
#define MINITEST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int g_tests_run;
extern int g_tests_failed;
extern const char* g_current_test;

#define TEST_BEGIN(name) \
	do { \
		g_current_test = (name); \
		printf("  [TEST] %s\n", g_current_test); \
	} while (0)

#define TEST_ASSERT(cond) \
	do { \
		g_tests_run++; \
		if (!(cond)) { \
			fprintf( \
				stderr, \
				"  [FAIL] %s:%d: %s\n", \
				g_current_test, \
				__LINE__, \
				#cond \
			); \
			g_tests_failed++; \
		} \
	} while (0)

#define TEST_ASSERT_EQ_INT(expected, actual) \
	do { \
		g_tests_run++; \
		if ((expected) != (actual)) { \
			fprintf( \
				stderr, \
				"  [FAIL] %s:%d: expected %d, got %d\n", \
				g_current_test, \
				__LINE__, \
				(int)(expected), \
				(int)(actual) \
			); \
			g_tests_failed++; \
		} \
	} while (0)

#define TEST_ASSERT_STR_EQ(expected, actual) \
	do { \
		g_tests_run++; \
		if (strcmp((expected), (actual)) != 0) { \
			fprintf( \
				stderr, \
				"  [FAIL] %s:%d: expected \"%s\", got \"%s\"\n", \
				g_current_test, \
				__LINE__, \
				(expected), \
				(actual) \
			); \
			g_tests_failed++; \
		} \
	} while (0)

int minitest_report(void);

#endif	// MINITEST_H
