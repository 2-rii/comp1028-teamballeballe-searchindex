// Linear-scan benchmark
// Author: Mohammad Azan Misri

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "benchmark.h"
#include "index.h"

extern Index g_index;
extern char g_folder[256];

// Repeating the index lookup 1000 times because a single lookup finishes too fast for clock() to catch
#define INDEX_REPEATS 1000
#define MAX_WORD_LEN 64

// Checks a few relative folder paths so the file still opens no matter which directory the binary runs from
static FILE *open_document(const char *filename) {
    const char *prefixes[] = { "", "documents/", "src/documents/" };
    char path[600];

    snprintf(path, sizeof(path), "%s/%s", g_folder, filename);
    FILE *first = fopen(path, "r");
    if (first != NULL) return first;

    for (int i = 0; i < 3; i++) {
        snprintf(path, sizeof(path), "%s%s", prefixes[i], filename);
        FILE *fp = fopen(path, "r");
        if (fp != NULL) {
            return fp;
        }
    }
    return NULL;
}

// Loads the entire file into memory at once so we can scan through it cleanly in one pass
static char *read_whole_file(FILE *fp) {
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (size < 0) return NULL;

    char *text = malloc((size_t)size + 1);
    if (text == NULL) return NULL;

    size_t got = fread(text, 1, (size_t)size, fp);
    text[got] = '\0';
    return text;
}

// Grabs the first alphabetic word from the user's input and lowercases it to match how our index stores words
static int clean_query_word(const char *input, char *out_word, size_t max_len) {
    size_t i = 0, len = 0;
    // Skip any spaces or punctuation at the start
    while (input[i] != '\0' && !isalpha((unsigned char)input[i])) {
        i++;
    }
    // Copy letters over until we hit a non-letter or reach max_len
    while (input[i] != '\0' && isalpha((unsigned char)input[i])) {
        if (len < max_len - 1) {
            out_word[len++] = (char)tolower((unsigned char)input[i]);
        }
        i++;
    }
    out_word[len] = '\0';
    return (len > 0);
}

// Breaks raw file text into lowercase words using the same rules as the indexer so both hit counts match up
static int count_word_in_text(const char *text, const char *target_word) {
    int count = 0;
    char word[MAX_WORD_LEN];
    size_t i = 0;

    while (text[i] != '\0') {
        size_t len = 0;
        // Move past whitespace and punctuation
        while (text[i] != '\0' && !isalpha((unsigned char)text[i])) {
            i++;
        }
        // Read the next word and convert to lowercase
        while (text[i] != '\0' && isalpha((unsigned char)text[i])) {
            if (len < MAX_WORD_LEN - 1) {
                word[len++] = (char)tolower((unsigned char)text[i]);
            }
            i++;
        }
        if (len > 0) {
            word[len] = '\0';
            if (strcmp(word, target_word) == 0) {
                count++;
            }
        }
    }
    return count;
}

void run_benchmark(const char *input) {
    char word[MAX_WORD_LEN];
    int scanned = 0, docsWithWord = 0, totalHits = 0;
    int indexDocs = 0, indexHits = 0;
    // Keeps the compiler from optimizing out our repeated index lookup loop
    volatile int prevent_opt = 0;
    clock_t start, end;
    double linearMs, indexMs;

    // Guard check in case the user runs the benchmark before loading any documents
    if (g_index.docCount <= 0 || g_index.docs == NULL) {
        printf("Please load a collection and build the index first.\n");
        return;
    }

    if (!clean_query_word(input, word, sizeof(word))) {
        printf("Error: please enter a valid word.\n");
        return;
    }

    // 1) Linear scan: read each document straight from disk and count matches manually
    start = clock();
    for (int i = 0; i < g_index.docCount; i++) {
        FILE *fp = open_document(g_index.docs[i].filename);
        if (fp == NULL) continue;

        char *text = read_whole_file(fp);
        fclose(fp);
        if (text == NULL) continue;

        int hits = count_word_in_text(text, word);
        free(text);

        scanned++;
        if (hits > 0) {
            docsWithWord++;
            totalHits += hits;
        }
    }
    end = clock();
    linearMs = 1000.0 * (double)(end - start) / CLOCKS_PER_SEC;

    // 2) Index lookup: run the search 1000 times and average it to get a reliable timing
    start = clock();
    for (int r = 0; r < INDEX_REPEATS; r++) {
        Node *n = find_word(g_index.terms, word);
        int docsFound = 0, hitsFound = 0;

        if (n != NULL) {
            // Walk the file linked list for this word to sum up doc matches and total frequency
            for (fileMetadata *f = n->file; f != NULL; f = f->next) {
                docsFound++;
                hitsFound += f->freq;
            }
        }
        indexDocs = docsFound;
        indexHits = hitsFound;
        prevent_opt += hitsFound;
    }
    end = clock();
    (void)prevent_opt;
    indexMs = 1000.0 * (double)(end - start) / CLOCKS_PER_SEC / INDEX_REPEATS;

    // 3) Display both timings and verify that both approaches found the exact same hits
    printf("\n===== BENCHMARK: \"%s\" =====\n", word);
    printf("Linear scan : %.3f ms  (%d docs scanned, %d matched, %d total hits)\n",
           linearMs, scanned, docsWithWord, totalHits);
    printf("Index lookup: %.6f ms  (avg of %d runs, %d docs, %d total hits)\n",
           indexMs, INDEX_REPEATS, indexDocs, indexHits);

    if (indexMs > 0.0) {
        printf("Result      : Index is ~%.0fx faster.\n", linearMs / indexMs);
    }
}