/*
 * Linear-scan benchmark
 * Author: Mohammad Azan Misri
 * Date: 4 Dec 2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "benchmark.h"
#include "index.h"

extern Index g_index;

#define INDEX_REPEATS 1000
#define MAX_WORD_LEN 64

static FILE *open_document(const char *filename) {
    const char *prefixes[] = { "", "documents/", "src/documents/" };
    char path[600];

    for (int i = 0; i < 3; i++) {
        snprintf(path, sizeof(path), "%s%s", prefixes[i], filename);
        FILE *fp = fopen(path, "r");
        if (fp != NULL) {
            return fp;
        }
    }
    return NULL;
}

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

/* Extract first lowercase alphabetic word from input */
static int clean_query_word(const char *input, char *out_word, size_t max_len) {
    size_t i = 0, len = 0;
    while (input[i] != '\0' && !isalpha((unsigned char)input[i])) {
        i++;
    }
    while (input[i] != '\0' && isalpha((unsigned char)input[i])) {
        if (len < max_len - 1) {
            out_word[len++] = (char)tolower((unsigned char)input[i]);
        }
        i++;
    }
    out_word[len] = '\0';
    return (len > 0);
}

/* Count how many times target_word appears in raw text */
static int count_word_in_text(const char *text, const char *target_word) {
    int count = 0;
    char word[MAX_WORD_LEN];
    size_t i = 0;

    while (text[i] != '\0') {
        size_t len = 0;
        while (text[i] != '\0' && !isalpha((unsigned char)text[i])) {
            i++;
        }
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
    volatile int prevent_opt = 0;
    clock_t start, end;
    double linearMs, indexMs;

    if (g_index.doc_count <= 0 || g_index.docs == NULL) {
        printf("Please load a collection and build the index first.\n");
        return;
    }

    if (!clean_query_word(input, word, sizeof(word))) {
        printf("Error: please enter a valid word.\n");
        return;
    }

    /* 1) Linear scan: read every document from disk */
    start = clock();
    for (int i = 0; i < g_index.doc_count; i++) {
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

    /* 2) Index lookup: repeated 1000 times for accurate timing */
    start = clock();
    for (int r = 0; r < INDEX_REPEATS; r++) {
        Node *n = find_word(g_index.terms, word);
        int docsFound = 0, hitsFound = 0;

        if (n != NULL) {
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

    /* 3) Print comparison */
    printf("\n===== BENCHMARK: \"%s\" =====\n", word);
    printf("Linear scan : %.3f ms  (%d docs scanned, %d matched, %d total hits)\n",
           linearMs, scanned, docsWithWord, totalHits);
    printf("Index lookup: %.6f ms  (avg of %d runs, %d docs, %d total hits)\n",
           indexMs, INDEX_REPEATS, indexDocs, indexHits);

    if (indexMs > 0.0) {
        printf("Result      : Index is ~%.0fx faster.\n", linearMs / indexMs);
    }
}