/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** main
*/

#include "minishell2.h"
#include "my.h"

int main(int argc, char **argv, char **env)
{
    shell_t shell;

    if (argc != 1 || argv[0] == NULL) {
        my_putstr_err("Usage: ./mysh\n");
        exit(84);
    }
    start_shell(&shell, env);
    if (!isatty(STDIN_FILENO)) {
        my_shell(&shell);
        return 0;
    }
    while (true)
        my_tty_shell(&shell);
    my_exit(&shell, NULL);
    return 0;
}
