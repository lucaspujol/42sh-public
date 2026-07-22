/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** lexer
*/

#ifndef LEXER_H_
    #define LEXER_H_

    #include <stdlib.h>
    #include "token.h"

typedef struct lexer_s {
    char *content;
    size_t cursor;
    size_t len;
} lexer_t;

typedef struct token_s token_t;

// Return a lexer instance
lexer_t *create_lexer(char *content);

// Destroys the lexer instance
void destroy_lexer(lexer_t *lexer);

// Returns the next token from the lexer, advancing the cursor
token_t next_token(lexer_t *lexer);

// Returns the next token from the lexer without advancing the cursor
token_t peek_token(lexer_t *lexer);

#endif /* LEXER_H_ */
