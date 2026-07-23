// main.c

#include <stdio.h>              // For fprintf(), "stderr"
#include <stdlib.h>             // For exit(), "EXIT_CODE_SIGINT"
#include <signal.h>             // For signal handling (SIGINT)

#include "program_config.h"     // For "PROMPT_EXIT_SIGINT" and "EXIT_CODE_SIGINT"
#include "program_utils.h"      // For init_program_environment() and "g_is_interrupted"
#include "business_logic.h"     // For business_func()

static void ctrlc_handler(int sig)
{
    (void)sig;
    g_is_interrupted = 1;
    fprintf(stderr, "%s", PROMPT_EXIT_SIGINT);
    exit(EXIT_CODE_SIGINT);
}

int main(int argc, char* argv[])
{
    // For Ctrl+C interruption
#ifdef _WIN32
    signal(SIGINT, ctrlc_handler);
#else
    struct sigaction sa;
    sa.sa_handler = ctrlc_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
#endif

    if (!init_program_environment(argc, argv))
    {
        exit(EXIT_CODE_ERR);
    }

    // Program entry is here
    business_func();

    return 0;
}
