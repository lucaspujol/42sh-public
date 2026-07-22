/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** token_getter
*/

#ifndef TOKEN_GETTER_H_
    #define TOKEN_GETTER_H_

    #include <stdlib.h>
    #include <string.h>
    #include "../lexer.h"

typedef struct keyword_s {
    char *keyword;
    token_type_t type;
} keyword_t;

token_t get_end_token(lexer_t *lexer);
token_t get_semicolon_token(lexer_t *lexer);
token_t get_quote_token(lexer_t *lexer);
token_t get_pipe_or_or_token(lexer_t *lexer);
token_t get_and_or_backg_token(lexer_t *lexer);
token_t get_redirect_token(lexer_t *lexer);
token_t get_redirect_error_token(lexer_t *lexer);
token_t get_redirect_both_token(lexer_t *lexer);
token_t get_paren_token(lexer_t *lexer);
token_t get_equals_token(lexer_t *lexer);
token_t get_word_token(lexer_t *lexer);

#endif /* !TOKEN_GETTER_H_ */
