// Tokenizer Index File
// Author: Muhammad Raza


#ifndef TOKENIZER_H
#define TOKENIZER_H

#define MAX_TOKEN_LENGTH 50
#define MAX_TOKENS 1000

void to_lowercase(char text[]);
void replace_punctuation(char text[]);
int split_into_tokens(char text[], char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH]);
int remove_empty_tokens(char tokens[][MAX_TOKEN_LENGTH], int token_count);
int count_unique_terms(char tokens[][MAX_TOKEN_LENGTH], int token_count);
int is_stopword(char word[]);
int remove_stopwords(char tokens[][MAX_TOKEN_LENGTH], int token_count);

#endif