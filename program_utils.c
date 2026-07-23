// program_utils.c

#include "program_utils.h"

#include <stdio.h>				// For printf(), fprintf(), fopen() and "stderr"
#include <stdlib.h>				// For exit(), snprintf()
#include <string.h>				// For strcmp(), strrchr() and snprintf()
#include <stdbool.h>				// For "file_exists()" and "init_program_environment()"

#include "program_config.h"		// For "DATA_DIR", "VERSION_NUM" and path globals
#include "print_exp_utils.h"	// For get_display_width()

#ifdef _WIN32
#include <windows.h>			// For GetModuleFileNameA(), Sleep() and console setup
#else
#include <errno.h>				// For "errno"
#include <time.h>				// For nanosleep()
#include <unistd.h>				// For readlink()
#if defined(__APPLE__)
#include <mach-o/dyld.h>		// For _NSGetExecutablePath()
#endif
#endif

// Global variables
// For data file paths
char g_path_experiments[1024] = DATA_FILE_EXPERIMENTS;
char g_path_students[1024] = DATA_FILE_STUDENTS;
char g_path_schedule[1024] = DATA_FILE_SCHEDULE;
char g_path_holidays[1024] = DATA_FILE_HOLIDAYS;

volatile sig_atomic_t g_is_interrupted = 0;

// For delay_ms()
const unsigned int MS_MAX_DELAY = 10 * 60 * 1000;	// 10 minutes
const unsigned int MS_PER_SEC = 1000;
// For countdown_exit()
const int DEFAULT_EXIT_COUNTDOWN = 3;

static void set_data_paths_from_dir(const char* data_dir)
{
	snprintf(g_path_experiments, sizeof(g_path_experiments), "%s/experiments.txt", data_dir);
	snprintf(g_path_students, sizeof(g_path_students), "%s/students.txt", data_dir);
	snprintf(g_path_schedule, sizeof(g_path_schedule), "%s/schedule.txt", data_dir);
	snprintf(g_path_holidays, sizeof(g_path_holidays), "%s/holidays.txt", data_dir);
}

static bool file_exists(const char* path)
{
	FILE* fp = fopen(path, "r");
	if (fp == NULL)
	{
		return false;
	}

	fclose(fp);
	return true;
}

static bool resolve_default_data_dir(char* out_dir, size_t out_size)
{
	char exe_path[1024] = { 0 };

#ifdef _WIN32
	DWORD len = GetModuleFileNameA(NULL, exe_path, (DWORD)sizeof(exe_path));
	if (len == 0 || len >= sizeof(exe_path))
	{
		return false;
	}

	char* slash = strrchr(exe_path, '\\');
	if (slash == NULL)
	{
		return false;
	}
	*slash = '\0';
#else
#if defined(__APPLE__)
	uint32_t buf_size = (uint32_t)sizeof(exe_path);
	if (_NSGetExecutablePath(exe_path, &buf_size) != 0)
	{
		return false;
	}
#else
	ssize_t len = readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
	if (len <= 0)
	{
		return false;
	}
	exe_path[len] = '\0';
#endif

	char* slash = strrchr(exe_path, '/');
	if (slash == NULL)
	{
		return false;
	}
	*slash = '\0';
#endif

	snprintf(out_dir, out_size, "%s/%s", exe_path, DATA_DIR);

	char test_path[1024] = { 0 };
	snprintf(test_path, sizeof(test_path), "%s/experiments.txt", out_dir);
	return file_exists(test_path);
}

static void enable_windows_console_features(void)
{
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	HANDLE stdout_handle = GetStdHandle(STD_OUTPUT_HANDLE);
	if (stdout_handle != INVALID_HANDLE_VALUE)
	{
		DWORD mode = 0;
		if (GetConsoleMode(stdout_handle, &mode))
		{
			SetConsoleMode(stdout_handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
		}
	}
#endif
}

static void print_usage(const char* program_name)
{
	printf(
		"用法 / Usage: %s [选项 / options]\n"
		"\n"
		"选项 / Options:\n"
		"  --data-dir <目录|path>  数据目录 / data directory (contains experiments.txt, etc.)\n"
		"  --version               显示版本 / show version\n"
		"  --help                  显示帮助 / show this help message\n",
		program_name
	);
}

bool init_program_environment(int argc, char* argv[])
{
	const char* program_name = (argc > 0 && argv[0] != NULL) ? argv[0] : PROGRAM_ACRONYM;
	const char* custom_data_dir = NULL;

	for (int i = 1; i < argc; i++)
	{
		if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0)
		{
			print_usage(program_name);
			exit(EXIT_CODE_NORMAL);
		}
		else if (strcmp(argv[i], "--version") == 0 || strcmp(argv[i], "-V") == 0)
		{
			printf(
				"%s %s (%s / %s)\n",
				PROGRAM_ACRONYM,
				VERSION_NUM,
				VERSION_EDITION_ZH,
				VERSION_EDITION_EN
			);
			exit(EXIT_CODE_NORMAL);
		}
		else if (strcmp(argv[i], "--data-dir") == 0)
		{
			if (i + 1 >= argc)
			{
				fprintf(stderr, "[%s] Error: --data-dir requires a directory path.\n", __func__);
				return false;
			}
			custom_data_dir = argv[++i];
		}
		else
		{
			fprintf(
				stderr,
				"[%s] Error: Unknown option \"%s\". Use --help for usage.\n",
				__func__,
				argv[i]
			);
			return false;
		}
	}

	enable_windows_console_features();

	if (custom_data_dir != NULL)
	{
		set_data_paths_from_dir(custom_data_dir);
	}
	else
	{
		char default_data_dir[1024] = { 0 };
		if (resolve_default_data_dir(default_data_dir, sizeof(default_data_dir)))
		{
			set_data_paths_from_dir(default_data_dir);
		}
		else
		{
			set_data_paths_from_dir(DATA_DIR);
		}
	}

	if (
		!file_exists(g_path_experiments) ||
		!file_exists(g_path_students) ||
		!file_exists(g_path_schedule) ||
		!file_exists(g_path_holidays)
	)
	{
		fprintf(
			stderr,
			"[%s] Error: Required data files not found.\n"
			"  experiments: %s\n"
			"  students:    %s\n"
			"  schedule:    %s\n"
			"  holidays:    %s\n"
			"Place the \"%s\" folder next to the executable, or use --data-dir.\n",
			__func__,
			g_path_experiments,
			g_path_students,
			g_path_schedule,
			g_path_holidays,
			DATA_DIR
		);
		return false;
	}

	return true;
}

void delay_ms(unsigned int ms)
{
	// Parameter validation
	if (ms == 0)
	{
		return;
	}

	if (ms > MS_MAX_DELAY)
	{
		fprintf(
			stderr,
			"[%s] Warning: Delay ms (%u) exceeds max allowed (%u), clamping to max.\n",
			__func__,
			ms,
			MS_MAX_DELAY
		);
		ms = MS_MAX_DELAY;
	}

#ifdef _WIN32	// For Windows
	Sleep(ms);

#else			// For Linux / Mac
	struct timespec req, rem;
	req.tv_sec = ms / 1000;
	req.tv_nsec = (long)(ms % 1000) * 1000000L;
	while (nanosleep(&req, &rem) == -1)
	{
		if (errno != EINTR)
		{
			fprintf(
				stderr,
				"[%s] Error: nanosleep failed (sec=%ld, nsec=%ld), errno=%d\n",
				__func__,
				(long)req.tv_sec,
				(long)req.tv_nsec,
				errno
			);
			break;
		}
		req = rem;
	}

#endif
}

void countdown_exit(int seconds)
{
	// Invalid (negative) seconds obtained
	if (seconds < 0)
	{
		fprintf(
			stderr,
			"[%s] Error: Invalid countdown seconds passed to countdown_exit().\n",
			__func__
		);
		exit(EXIT_CODE_ERR);
	}

	// Positive seconds obtained, start countdown
	else if (seconds > 0)
	{
		printf("\n");
		for (int countdown = seconds; countdown >= 1; countdown--)
		{
			printf(PROMPT_COUNTDOWN_EXITING, countdown);
			fflush(stdout);
			delay_ms(MS_PER_SEC);
		}
	}

	printf("%s", PROMPT_EXITED_SAFELY);
	fflush(stdout);

	if (seconds > 0)
	{
		int padding_num = get_display_width(PROMPT_DEFAULT_COUNTDOWN_EXITING) -
			get_display_width(PROMPT_EXITED_SAFELY);
		if (padding_num > 0)
		{
			for (int i = 0; i < padding_num; i++)
			{
				printf("%s", SPACE);
				fflush(stdout);
			}
		}
	}
	printf("\n");

	exit(EXIT_CODE_NORMAL);
}

int min_2ints(const int a, const int b)
{
	return a < b ? a : b;
}

int min_3ints(const int a, const int b, const int c)
{
	return min_2ints(min_2ints(a, b), c);
}
