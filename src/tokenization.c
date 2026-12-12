// Tokenizer
// Author(s): Ayaan Sheikh & Mohammad Azaan Misri


#include <stdio.h> /*for printf*/
#include <ctype.h> /*for tolower*/
#include <string.h> /*for strtok*/
#include "tokenizer.h"
/*
*point 1: convert text to lowercase 
"Solar" and "solar" must be treated as the same word.
                                                        */
void to_lowercase(char  text[])
{
 int i ;
/* go through every character until we reach the end of the string ('0')*/
    for (i = 0; text[i] != '\0'; i++)
    {               /* tolower() changes 'A' to 'a' . Other character stay the same .
        the (unsigned Char ) part is just a safety rule for the ctype functions.*/
        text[i] = tolower((unsigned char)text[i]);
    }
}


/*                           
 * POINT2 : Handle punctuation 
 * Every chracter that is Not a letter or a number becomes space.
 * *Example: 'Hello, World!' becomes 'Hello World'
 *                                                                   */

 void replace_punctuation(char text[])
{
    int i;
    for (i = 0; text[i] != '\0'; i++)
    {
         /* isalnum() is true for letters (a-z) and digot (0-9).
         The '!' means "not, so this checks for anything else .*/
         if (!isalnum((unsigned char)text[i]))
         {
             text[i] = ' '; /*replace punctuation with space*/
         }
    }
} 


/*
* POINT3: Split the text into words (tokens)
*After point 2, words are separated by spaces, so we cut at the spaces.so we cut at the spaces .
* Each words is saved in the 'tokens' array.
* The function returns the number of words found.
* Example: "Hello World" becomes tokens[0] = "Hello" and tokens[1] = "World" and the function returns 2.
*/
int split_into_tokens(char text[], char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH])
{
    int count =0;

    /* strtok() cuts the text at every space and gives us one word at a time.
    The first call needs the text .*/
    char *token = strtok(text, " ");

    while (token != NULL && count < MAX_TOKENS)
    {
        /* copy the token into the tokens array 
        *strncpy copies at most MAX_WORD_LENGTH - 1 letters , so very long word cannot overflow our array */
        strncpy(tokens[count], token, MAX_TOKEN_LENGTH - 1);

        /* Make sure the word always end with '\0' */
        tokens[count][MAX_TOKEN_LENGTH - 1] = '\0';

        count++;
        /* Later calls use Null , which means "continue with the same text"*/
        token = strtok(NULL, " ");
    }

    return count;
}


/*
*POINT4: IGNORE EMPTY TOKENS
*AN EMPTY TOKEN IS AWORD WITH NO LETTERS (ITS LENGHT IS ZERO)
* we only keep the words that are not empty,moving them to the front of the array. returns the new number
*/
int remove_empty_tokens(char tokens[][MAX_TOKEN_LENGTH], int token_count)
{
    int new_count = 0;   /* how many good words we have kept so far */
    int i;

    for (i = 0; i < token_count; i++)
    {
        /* strlen() gives the number of letteers. 0 means empty. */
        if (strlen(tokens[i]) > 0)
        {
            strcpy(tokens[new_count], tokens[i]);
            new_count++;
        }
    }

    return new_count;
}

/*
 * POINT 5: Count unique terms
 * Total terms = how many words in total including repeats.
 * Unique terms = how many DIFFERENT words.
 * Example: "energy solar energy" -> total = 3 unique = 2
 * Idea: for each word look at all the words BEFORE it.
 * If we never saw it before, it is a new unique word.
 */
int count_unique_terms(char tokens[][MAX_TOKEN_LENGTH], int token_count)
{
    int unique = 0;
    int i;
    int j;
    int seen_before;

    for (i = 0; i < token_count; i++)
    {
        seen_before = 0;   /* 0 means not seen yet */

        for (j = 0; j < i; j++)
        {
            //strcmp() returns 0 when the two words are exactly the same 
            if (strcmp(tokens[i], tokens[j]) == 0)
            {
                seen_before = 1;
                break;   // no need to keep checking 
            }
        }

        if (seen_before == 0)
        {
            unique++;
        }
    }

    return unique;
}

/* POINT 6: Stopword list
 * Stopwords are very common words that do not help when searching
 * Our rule: any word in this list is removed
 * The list ends with NULL so we know where it stops
 */
const char *stopwords[] = {
    "a", "about", "above", "after", "again", "against", "all", "also", "am",
    "an", "and", "any", "are", "as", "at", "be", "because", "been", "before",
    "being", "below", "between", "both", "but", "by", "can", "could", "did",
    "do", "does", "doing", "down", "during", "each", "few", "for", "from",
    "further", "had", "has", "have", "having", "he", "her", "here", "hers",
    "herself", "him", "himself", "his", "how", "i", "if", "in", "into", "is",
    "it", "its", "itself", "just", "me", "more", "most", "mr", "my", "myself",
    "no", "nor", "not", "now", "of", "off", "on", "once", "only", "or",
    "other", "our", "ours", "ourselves", "out", "over", "own", "said", "same",
    "she", "should", "so", "some", "such", "than", "that", "the", "their",
    "theirs", "them", "themselves", "then", "there", "these", "they", "this",
    "those", "through", "to", "too", "under", "until", "up", "very", "was",
    "we", "were", "what", "when", "where", "which", "while", "who", "whom",
    "why", "will", "with", "would", "you", "your", "yours", "yourself",
    "yourselves", NULL
};

//Returns 1 if the word is a stopword, otherwise returns 0 
int is_stopword(char word[]){
    int i;

    if (strlen(word) < 2){      // one-letter leftovers like the s and t from 's and n't 
        return 1;
    }

    for (i = 0; stopwords[i] != NULL; i++){
        if (strcmp(word, stopwords[i]) == 0){
            return 1;           /* found it, so it is a stopword */
        }
    }
    return 0;                   /* not in the list */
}

/* Keeps only the words that are NOT stopwords.
   Returns the new number of words. */
int remove_stopwords(char tokens[][MAX_TOKEN_LENGTH], int token_count)
{
    int new_count = 0;
    int i;

    for (i = 0; i < token_count; i++)
    {
        if (!is_stopword(tokens[i]))
        {
            strcpy(tokens[new_count], tokens[i]);
            new_count++;
        }
    }

    return new_count;
}