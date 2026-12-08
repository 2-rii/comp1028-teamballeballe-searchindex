// Relevance Ranking
// Author: Ammar Ali Farooqi


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "index.h" //gives Node, fileMetadata, Document and Index
#include "tokenizer.h" //tokenizer functions
#define MAX_QUERY_TEXT 512 //the biggest query to copy into the tokenizer
#define MAX_QUERY_TERMS 20 // the max amount of different words allowed in one query
#define MAX_WORD 64 //max length of a word that can be stored


extern Index g_index; //the global index, created in engine.c


typedef struct {
    int doc_id; // which document this result is for
    double score; // its relevance score
    unsigned int matched_mask; // the different query words it contains
} Result;

int tokenizequery(const char *query, char terms[][MAX_WORD], int maxTerms){ //turns the query into lowercase and returns how many it words found
    int n = 0; //how many words found so far
    char text[MAX_QUERY_TEXT]; //a copy of the query (the tokenizer changes the text it is given)
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH]; //the words the tokenizer finds
    int tokenCount; //amount of words the tokenizer found

    strncpy(text, query, sizeof(text) - 1); //copies the query but the right amount
    text[sizeof(text) - 1] = '\0'; //makes sure the copy ends like a string with \0 at the end
    to_lowercase(text); //same cleaning steps as the documents
    replace_punctuation(text);
    tokenCount = split_into_tokens(text, tokens);
    tokenCount = remove_empty_tokens(tokens, tokenCount);
    tokenCount = remove_stopwords(tokens, tokenCount);

    for (int i = 0; i < tokenCount && n < maxTerms; i++) {  //loops over the tokenizer's words
        int dup = 0;  //adds 1 if a word is duplicate or typed out twice

        for (int j = 0; j < n; j++) { // checks to see if the word is already saved or not
            if (strcmp(terms[j], tokens[i]) == 0) { dup = 1; break; } // if word is repeated then stop searching
        }
        if (!dup) { //if the word was not repeated
            strcpy(terms[n], tokens[i]); //copy the word in the next free space
            n++; //increment as one more word is saved
        }
    }
    return n; //returns the number off words that were saved
}


int compareResult(const void *a, const void *b){ //decides which result goes into qsort first
    const Result *r1 = (const Result *)a; //turns the geeneric pointer into a result pointer
    const Result *r2 = (const Result *)b; // does the same as above
    if (r1->score > r2->score) { //if r1 is higher so it goes into qsort first
        return -1;
    }
    if (r1->score < r2->score){ //if r2 is higher then it goes into qsort first
        return 1;
    }
    return r1->doc_id - r2->doc_id; //if they are  equal in score, the one with the lower docID goes in first
}

int rankDocs(const char *query, Node *head, int count, Result **results_out){ //scores every document and returns how many matched,gives -1 for empty query
    char terms[MAX_QUERY_TERMS][MAX_WORD]; //list of the words from the query
    Result *all;
    int numTerms; //number of words in the query
    int n = 0; //how many documents matched
    *results_out = NULL;

    numTerms = tokenizequery(query, terms, MAX_QUERY_TERMS);
    if (numTerms == 0) { //if no words searched
        printf("your query is empty, or has no searchable words\n");
        return -1; // -1 means an error
    }
    if (count <= 0) { //if no documents were loaded
        printf("no documents have been loaded\n");
        return -1;
    }

    all = calloc(count, sizeof(Result));  //one Result per document, all start at 0
    if (all == NULL) { //no more memory left in the commputer
        printf("out of memory\n");
        return -1;
    }
    for (int i = 0; i < count; i++) //goes through every document
        all[i].doc_id = i;  // slot i belongs to document i

    for (int t = 0; t < numTerms; t++) { //goes through all the words
        Node *found = find_word(head, terms[t]); //looks for the word in inverted index
        fileMetadata *p; //points to a document one at a time that contain the word 
        if (found == NULL) //if word isnt in anny document
            continue; //skip word
        for (p = found->file; p != NULL; p = p->next) { //goes through the documents containing this word
            if (p->doc_id < 0 || p->doc_id >= count) //ignores an invalid ID
                continue;
            all[p->doc_id].score += p->freq; //adds the number of times the word appears in the document
            all[p->doc_id].matched_mask |= (1u << t); // marks that word 't' is in the document
        }
    }
    for (int i = 0; i < count; i++) { //goes through all documents again
        if (all[i].matched_mask != 0) //checks if document matched atleast one query word
            all[n++] = all[i]; //moves it to front of the list
    }
    if (n == 0) { //if nothing matched
        free(all); //free memory
        return 0; //means that the search finished without error but there were no matches
    }
    qsort(all, n, sizeof(Result), compareResult); //sorts by score first,if a tie then by ID
    *results_out = all; //gives the sorted array back
    return n; //returns number of matches
}

void printResults(FILE *out, Result *results, int n, Document *docs, int resultstoshow, const char *query){ //writes the top result to 'out'
    char terms[MAX_QUERY_TERMS][MAX_WORD]; //query words
    int numTerms; //number of query words
    if (n <= 0) { //0 matches
        fprintf(out, "no matches found for \"%s\"\n", query);
        return;
    }
    numTerms = tokenizequery(query, terms, MAX_QUERY_TERMS); //same query gives the same word order as rankDocs
    if (resultstoshow < 1){ //user asked for an invalid number
        resultstoshow = 10; //show 10 if the number is invalid
    }
    if (resultstoshow > n) { //user asked for too many results
        resultstoshow = n; //only shows what is available
    }

    fprintf(out, "\nTop %d of %d matching documents for \"%s\":\n", resultstoshow, n, query); //title line
    fprintf(out, "%-5s %-6s %-24s %-8s %s\n", "Rank", "ID", "File", "Score", "Matched terms"); //column heading

    for (int i = 0; i < resultstoshow; i++) { //one row for each result starting with the highest
        int first = 1; //if 1 means a word hasnt been printed yet, and a comma is not added before the new word
        fprintf(out, "%-5d %-6d %-24s %-8.2f ", i + 1, results[i].doc_id, docs[results[i].doc_id].filename, results[i].score); //prints the rank, ID, file name and the score
        for (int t = 0; t < numTerms; t++) { //goes through every query word
            if (results[i].matched_mask & (1u << t)) { //did the document contain query word 't'
                fprintf(out, "%s%s", first ? "" : ", ", terms[t]); //prints the word with a comma before it, unless it is the first word
                first = 0; //first is 0 so a comma is needed from now
            }
        }
        fprintf(out, "\n"); //ends the row
    }
}

void searchDocs(const char *query, Node *head, Document *docs, int count, int resultstoshow){ //does a whole search, ranks documents and then shows the top ones
    Result *results; //pointer that will point to the sorted matches
    int n = rankDocs(query, head, count, &results); //does scoring and sorting

    if (n >= 0) {  //if -1 means rankDocs gave an error
        printResults(stdout, results, n, docs, resultstoshow, query); //gives results to the user
    }
    free(results); //frees the memory
}

void run_search(const char *query, int topN){ //the function the menu calls (userinterface.c). It searches the team's global index
    searchDocs(query, g_index.terms, g_index.docs, g_index.doc_count, topN);  // ranks and prints the top N results or tells user no matches
}