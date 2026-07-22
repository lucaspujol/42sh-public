/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** token
*/

#ifndef TOKEN_H_
    #define TOKEN_H_

    #include <stdlib.h>
    #include <stdio.h>
    #include <stdbool.h>

typedef enum token_type_e {
    UNKNOWN,
    WORD,
    SEMICOLON,
    PIPE,
    REDIRECT_IN,
    REDIRECT_OUT,
    HEREDOC,
    REDIRECT_APPEND,
    REDIRECT_ERROR,
    REDIRECT_BOTH,
    OR,
    AND,
    BACKGROUND,
    LPAREN,
    RPAREN,
    IF,
    THEN,
    ELIF,
    ELSE,
    FI,
    WHILE,
    DO,
    DONE,
    EQUALS,
    END
} token_type_t;

typedef struct token_s {
    token_type_t type;
    size_t text_start;
    size_t text_len;
    bool is_quoted;
    bool is_backticked;
} token_t;

typedef struct lexer_s lexer_t;

typedef token_t (*token_handler_t)(lexer_t *lexer);

void print_token(lexer_t *lexer, token_t token);
void print_token_stream(lexer_t *lexer);

#endif /* TOKEN_H_ */
