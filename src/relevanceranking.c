#include<ctype.h>
#define MAX_QUERY_TERMS 20  // the max amount of different words allowed in one query

typedef struct {
    int doc_id;         // which document this result is for
    int score;          // its relevance score
    int matched_terms;  // how many different query words it contains
} Result;

int tokenizeQuery(const char *query, char terms[][MAX_WORD], int maxTerms){ //turns the query into lowercase and returns how many it words found
    int n = 0;  // how many words found so far
    int i = 0;  // position in the query
}
    while (query[i] != '\0' && n < maxTerms) { // loops if query is not an empty
        char word[MAX_WORD];  // the word being built
        int len = 0; //amount of letters so far
        int dup = 0;  //adds 1 if a word is duplicate or typed out twice
    }
            while (query[i] != '\0' && !isalpha((unsigned char)query[i])) //skips spaces and punctuation
            i++;  //next letter

            if (query[i] == '\0')
            break;