#pragma once
#ifndef PROGRAM_UTILS_H
#define PROGRAM_UTILS_H

#include <signal.h>				// For "g_is_interrupted"
#include <stdbool.h>			// For "init_program_environment()"

extern volatile sig_atomic_t g_is_interrupted;

bool init_program_environment(int argc, char* argv[]);

void delay_ms(unsigned int ms);
#define DEFAULT_DELAY_MS_PRINTING_EXPS 10

void countdown_exit(int seconds);

int min_2ints(const int a, const int b);
int min_3ints(const int a, const int b, const int c);

#endif// PROGRAM_UTILS_H
