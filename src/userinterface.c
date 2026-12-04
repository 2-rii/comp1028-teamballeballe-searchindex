/*
- Part 7: Menu-Driven User Interface
- Author: [Mohammad Azan Misri]
- Date: 16 Nov 2026 (updated 4 Dec 2026)
- What it does: shows the menu, reads the user's choices safely,
- and calls my teammates' functions.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "index.h"
#include "benchmark.h"

/* Functions written by my teammates */
int  load_collection(const char *folder);
int  build_index(void);
void show_statistics(void);
void run_search(const char *query, int topN);
void view_document(int id);
int  save_report(const char *filename);
int  save_index(Node *invIndhead, const char *filename);   /* 0 = ok, -1 = error */
int  load_index(Node **head, const char *filename);        /* 0 = ok, -1 = error */

/* The global index. It is created in engine.c */
extern Index g_index;

/* Variables that remember what the user has done */
int docCount = 0;      /* number of loaded documents */
int indexBuilt = 0;    /* 1 = index is ready (built or loaded) */
int topN = 5;          /* how many results to show */

/* Read one line of text from the user */
void readLine(char *text, int size) {
    if (fgets(text, size, stdin) == NULL) {
        text[0] = '\0';
        return;
    }
    text[strcspn(text, "\n")] = '\0';   /* remove the Enter key */
}

/* Ask for a number. Returns 0 if the user types letters */
int readNumber(void) {
    char line[100];
    readLine(line, sizeof(line));
    return atoi(line);                  /* change text to number */
}

/* Show the menu */
void printMenu(void) {
    printf("\n===== DOCUMENT SEARCH ENGINE =====\n");
    printf("1. Load Collection\n");
    printf("2. Build Index\n");
    printf("3. Show Statistics\n");
    printf("4. Search\n");
    printf("5. View Document\n");
    printf("6. Save Results/Report\n");
    printf("7. Save Index\n");
    printf("8. Load Index\n");
    printf("9. Set Number of Results (now: %d)\n", topN);
    printf("10. Run Benchmark (Linear Scan vs Index)\n");
    printf("11. Exit\n");
    printf("==================================\n");
    printf("Enter your choice (1-11): ");
}

/* Option 1 */
void menuLoad(void) {
    char folder[256];

    printf("Enter folder name: ");
    readLine(folder, sizeof(folder));

    if (strlen(folder) == 0) {
        printf("Error: folder name is empty.\n");
        return;
    }

    docCount = load_collection(folder);
    indexBuilt = 0;                     /* old index is no longer valid */

    if (docCount <= 0) {
        docCount = 0;
        printf("Error: could not load any documents.\n");
    } else {
        printf("Loaded %d documents.\n", docCount);
    }
}

/* Option 2 */
void menuBuild(void) {
    if (docCount == 0) {
        printf("Please load a collection first (option 1).\n");
        return;
    }
    if (build_index() == 1) {
        indexBuilt = 1;
        printf("Index built successfully.\n");
    } else {
        printf("Error: could not build the index.\n");
    }
}

/* Option 3 */
void menuStatistics(void) {
    if (indexBuilt == 0) {
        printf("Please build the index first (option 2).\n");
        return;
    }
    show_statistics();
}

/* Option 4 */
void menuSearch(void) {
    char query[256];
    int i;
    int hasText = 0;

    if (indexBuilt == 0) {
        printf("Please build the index first (option 2).\n");
        return;
    }

    printf("Enter search query: ");
    readLine(query, sizeof(query));

    /* check that the query is not only spaces */
    for (i = 0; query[i] != '\0'; i++) {
        if (query[i] != ' ' && query[i] != '\t') {
            hasText = 1;
        }
    }
    if (hasText == 0) {
        printf("Error: the query is empty.\n");
        return;
    }

    run_search(query, topN);
}

/* Option 5 */
void menuView(void) {
    int id;

    if (docCount == 0) {
        printf("Please load a collection first (option 1).\n");
        return;
    }

    printf("Enter document ID (1 to %d): ", docCount);
    id = readNumber();

    if (id < 1 || id > docCount) {
        printf("Invalid document ID.\n");
        return;
    }
    view_document(id - 1);              /* teammates count from 0 */
}

/* Option 6 */
void menuSave(void) {
    if (indexBuilt == 0) {
        printf("Please build the index first (option 2).\n");
        return;
    }
    if (save_report("report.txt") == 1) {
        printf("Saved to report.txt\n");
    } else {
        printf("Error: could not save the report.\n");
    }
}

/* Option 7 */
void menuSaveIndex(void) {
    if (indexBuilt == 0) {
        printf("Please build or load an index first.\n");
        return;
    }
    if (save_index(g_index.terms, "index.txt") == 0) {    /* 0 means it worked */
        printf("Index saved to index.txt\n");
    } else {
        printf("Error: could not save the index.\n");
    }
}

/* Option 8 */
void menuLoadIndex(void) {
    if (docCount == 0) {
        printf("Please load a collection first (option 1).\n");
        return;
    }

    /* throw away any old index, so words are not added twice */
    if (g_index.terms != NULL) {
        free_nodes(g_index.terms);
        g_index.terms = NULL;
        indexBuilt = 0;
    }

    if (load_index(&g_index.terms, "index.txt") == 0) {   /* 0 means it worked */
        indexBuilt = 1;
        printf("Index loaded from index.txt\n");
    } else {
        indexBuilt = 0;
        printf("Error: could not load the index.\n");
    }
}

/* Option 9 */
void menuSetTopN(void) {
    int n;

    printf("Enter number of results (1 to 100): ");
    n = readNumber();

    if (n < 1 || n > 100) {
        printf("Invalid number. Keeping %d.\n", topN);
        return;
    }
    topN = n;
    printf("Now showing top %d results.\n", topN);
}

/* Option 10 */
void menuBenchmark(void) {
    char word[256];

    if (indexBuilt == 0) {
        printf("Please build or load the index first (option 2 or 8).\n");
        return;
    }

    printf("Enter word to benchmark: ");
    readLine(word, sizeof(word));
    run_benchmark(word);
}

/* The menu loop. main() in engine.c calls this. */
void run_menu(void) {
    int choice = 0;

    while (choice != 11) {
        printMenu();
        choice = readNumber();

        switch (choice) {
            case 1:  menuLoad();       break;
            case 2:  menuBuild();      break;
            case 3:  menuStatistics(); break;
            case 4:  menuSearch();     break;
            case 5:  menuView();       break;
            case 6:  menuSave();       break;
            case 7:  menuSaveIndex();  break;
            case 8:  menuLoadIndex();  break;
            case 9:  menuSetTopN();    break;
            case 10: menuBenchmark();  break;
            case 11: printf("Goodbye!\n"); break;
            default: printf("Invalid choice. Type 1 to 11.\n");
        }
    }
}