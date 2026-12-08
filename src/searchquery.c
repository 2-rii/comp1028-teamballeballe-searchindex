// Search Query
// Author: Ammar Ali Farooqi


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_QUERY_LEN 200 //the longest query line that can be read
#define DEFAULT_RESULTSTOSHOW 10 //how many results to show if user doesn't choose
#define MAX_RESULTSTOSHOW 1000 //the largest amount of results the user can ask for

int readline(char *text, int size){ //reads the line the user typed
    if (fgets(text, size, stdin) == NULL) { //reads what the user typed including spaces
        return 0; //nothing was read
    }
    if (strchr(text, '\n') == NULL) { //user typed too much
        int extra;
        while ((extra = getchar()) != '\n' && extra != EOF) //removes the extra letters so that they dont carry over to the next query
            ;
        printf("input was too long, only the first %d characters will be used\n", size - 1); //warns the user that they typed too much and some of their query is cut out
    } else {
        text[strcspn(text, "\n")] = '\0'; //removes the newline that fgets keeps
    }
    return 1;
}

int readResultstoshow(int defaultresult){ //asks how many results to show returns defaultresult if the user presses Enter or gives an invalid query
    char line[20]; //what the user types
    char *end; //where strtol stops reading
    long value; //the number the user typed

    printf("How many results do you want to see? (press Enter for %d): ", defaultresult);
    if (!readline(line, sizeof(line))) { //input finished
        return defaultresult;
    }
    if (line[0] == '\0') { //user pressed Enter
        return defaultresult;
    }
    value = strtol(line, &end, 10); // turns the text into a number
    while (*end == ' ') { //ignores the spaces after the number
        end++;
    }
    if (end == line || *end != '\0' || value < 1 || value > MAX_RESULTSTOSHOW) { //not a number, extra junk, or out of range
        printf("The number is invalid, showing %d results instead\n", defaultresult);
        return defaultresult;
    }
    return (int)value;
}

void searchMenu(Node *head, Document *docs, int count){ //asks the user for a search and goes through with it
    char query[MAX_QUERY_LEN]; //the users query
    char terms[MAX_QUERY_TERMS][MAX_WORD]; //the normalized query words
    int numTerms; //number of query words
    int resultstoshow; //number of results to show

    if (count <= 0) { //no documents loaded yet
        printf("no documents have been loaded yet, load the documents first\n");
        return;
    }
    if (head == NULL) { //if index is empty
        printf("the index is empty, please load the index first\n");
        return;
    }
    resultstoshow = readResultstoshow(DEFAULT_RESULTSTOSHOW); //asks how many results to show
    printf("\nEnter your search : ");
    if (!readline(query, sizeof(query))) { //input finished so stop
        return;
    }

    numTerms = tokenizequery(query, terms, MAX_QUERY_TERMS); //normalizes the query
    if (numTerms == 0) {  //invalid query eg only spaces or only punctuation marks
        printf("empty query, please type at least one word\n");
        return;
    }

    printf("searching for: "); //shows the user the normalized input
    for (int t = 0; t < numTerms; t++) { //goes through each query word
        printf("%s%s", t == 0 ? "" : ", ", terms[t]); //prints the word with a comma unless its the first one
    }
    printf("\n");
    if (numTerms == MAX_QUERY_TERMS) { //user inputted too many words so some were removed
        printf("(a query can search max %d different words)\n", MAX_QUERY_TERMS);
    }
    searchDocs(query, head, docs, count, resultstoshow); //finds, ranks and prints the matching documents
}