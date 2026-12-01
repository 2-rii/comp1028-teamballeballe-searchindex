// Statistics and Reporting 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stats.h"


/* A little box holding: a word plus how many times it appears overall.
   We need this to sort the words by popularity. */
typedef struct {
    const char *term;   // the word itself            
    long count;         //its total count everywhere 
} TermCount;

/* Comparison function for qsort the built in C sorting function.
 *   1. If the counts are different -> the BIGGER count comes first.
 *   2. If the counts are the same  -> sort A to Z ties handled consistently. */
static int compare_term_counts(const void *a, const void *b)
{
    const TermCount *x = (const TermCount *)a;
    const TermCount *y = (const TermCount *)b;

    if (x->count != y->count) {
        return (y->count > x->count) ? 1 : -1;
    }
    return strcmp(x->term, y->term);
}
/* Count how many documents contain this term (walk the fileMetadata list).
 *   1. Startt at the first fileMetadata.
 *   2. add 1 to the counter.
 *   3. Jump to the next fileMetadata.
 *   4. Stop when we hit NULL end of the list. */
static int count_fileMetadatas(const Node *t)
{
    int n = 0;
    const fileMetadata *p = t->file;

    while (p != NULL) {
        n++;
        p = p->next;
    }
    return n;
}

/* total times this term appears in all documents together.
   Same walk, but we add the frequency instead of 1. */
static long total_frequency(const Node *t)
{
    long sum = 0;
    const fileMetadata *p = t->file;

    while (p != NULL) {
        sum += p->freq;
        p = p->next;
    }
    return sum;
}

/* Count how many unique terms are in the index. */
static int count_terms(const Index *idx)
{
    int n = 0;
    const Node *t = idx->terms;

    while (t != NULL) {
        n++;
        t = t->next;
    }
    return n;
}

/*  1. collection statistics */
void write_collection_stats(FILE *out, const Index *idx)
{
    long total_terms = 0;
    int i;

    fprintf(out, "=== Collection Statistics ===\n");

    /* STEP 1: safety check. Nothing loaded -> say so and stop (no crash). */
    if (idx == NULL || idx->doc_count == 0) {
        fprintf(out, "No documents loaded yet.\n\n");
        return;
    }

    /* STEP 2: Add up the term count of every document. */
    for (i = 0; i < idx->doc_count; i++) {
        total_terms += idx->docs[i].total_terms;
    }

    /* STEP 3: Print the results.
       double makes C divide with decimals: 19/3 gives 6.33, not 6. */
    fprintf(out, "Number of documents      : %d\n", idx->doc_count);
    fprintf(out, "Total terms (with repeats): %ld\n", total_terms);
    fprintf(out, "Unique terms             : %d\n", count_terms(idx));
    fprintf(out, "Average terms per document: %.2f\n",
            (double)total_terms / idx->doc_count);
    fprintf(out, "\n");
}

/*  2. PER-DOCUMENT STATISTICS */
void write_document_stats(FILE *out, const Index *idx)
{
    int i;

    fprintf(out, "=== Per-Document Statistics ===\n");

    /* sTEP 1: Safety check again. */
    if (idx == NULL || idx->doc_count == 0) {
        fprintf(out, "No documents loaded yet.\n\n");
        return;
    }

    /* STEP 2: Table heading. %-30s = left-align in 30 characters. */
    fprintf(out, "%-4s %-30s %12s %12s\n",
            "ID", "File", "Total terms", "Unique terms");
    fprintf(out, "---- ------------------------------ ------------ ------------\n");

    /* STEP 3: One row per document. */
    for (i = 0; i < idx->doc_count; i++) {
        const Document *d = &idx->docs[i];   /* shortcut so we type less */

        fprintf(out, "%-4d %-30s %12d %12d\n",
                d->id, d->filename, d->total_terms, d->unique_terms);

        /* STEP 4: Warn if the file was empty. */
        if (d->total_terms == 0) {
            fprintf(out, "     ^ this document is empty\n");
        }
    }
    fprintf(out, "\n");
}

/* 3. INDEX STATISTICS  */
void write_index_stats(FILE *out, const Index *idx)
{
    const Node *t;
    long total_fileMetadatas = 0;          /* all term-document pairs added up  */
    int term_count = 0;               /* how many unique terms             */
    int longest = 0;                  /* biggest fileMetadata list so far       */
    const char *longest_term = NULL;  /* the term that owns that list      */

    fprintf(out, "=== Index Statistics ===\n");

    /* STEP 1: Safety check. No terms = index not built. */
    if (idx == NULL || idx->terms == NULL) {
        fprintf(out, "Index has not been built yet.\n\n");
        return;
    }

    /* STEP 2: Go through EVERY term in the index. */
    for (t = idx->terms; t != NULL; t = t->next) {

        /* STEP 3: Count how many documents contain this term. */
        int p = count_fileMetadatas(t);

        term_count++;
        total_fileMetadatas += p;

        /* STEP 4: Biggest fileMetadata list so far? Remember it. */
        if (p > longest) {
            longest = p;
            longest_term = t->word;
        }
    }

    /* STEP 5: Print everything. */
    fprintf(out, "Unique terms in index    : %d\n", term_count);
    fprintf(out, "fileMetadata entries (term-document pairs): %ld\n", total_fileMetadatas);
    fprintf(out, "Average fileMetadatas per term: %.2f\n",
            (double)total_fileMetadatas / term_count);
    fprintf(out, "Longest fileMetadata list     : \"%s\" (in %d documents)\n",
            longest_term, longest);
    fprintf(out, "\n");
}

/*  4. TOP-N MOST FREQUENT TERMS  */
void write_top_terms(FILE *out, const Index *idx, int n)
{
    int term_count, i;
    TermCount *list;
    const Node *t;

    fprintf(out, "=== Top %d Most Frequent Terms ===\n", n);

    /* STEP 1: Safety check (also stops silly requests like n = -5). */
    if (idx == NULL || idx->terms == NULL || n <= 0) {
        fprintf(out, "Nothing to show.\n\n");
        return;
    }

    /* STEP 2: Count the terms so we know how big an array to make. */
    term_count = count_terms(idx);

    /* STEP 3: Ask for memory (malloc). ALWAYS check it worked. */
    list = (TermCount *)malloc(term_count * sizeof(TermCount));
    if (list == NULL) {
        fprintf(out, "Out of memory.\n\n");
        return;
    }

    /* STEP 4: Copy every term + total count from the linked list into the
               array (sorting works on arrays, not linked lists). */
    i = 0;
    for (t = idx->terms; t != NULL; t = t->next) {
        list[i].term  = t->word;
        list[i].count = total_frequency(t);
        i++;
    }

    /* STEP 5: Sort using our comparison function. */
    qsort(list, term_count, sizeof(TermCount), compare_term_counts);

    /* STEP 6: Can't show more terms than exist. */
    if (n > term_count) {
        n = term_count;
    }

    /* STEP 7: Print the top n. */
    fprintf(out, "%-5s %-25s %10s\n", "Rank", "Term", "Count");
    for (i = 0; i < n; i++) {
        fprintf(out, "%-5d %-25s %10ld\n", i + 1, list[i].term, list[i].count);
    }
    fprintf(out, "\n");

    /* STEP 8: Give the memory back. Forgetting this = memory leak */
    free(list);
}

/* MENU FUNCTIONS (call these from main.c)  */

/* "Show Statistics": print all four sections on the screen. */
void show_statistics(const Index *idx)
{
    write_collection_stats(stdout, idx);
    write_document_stats(stdout, idx);
    write_index_stats(stdout, idx);
    write_top_terms(stdout, idx, 10);
}

/* "Save Report": same four sections, written into a file.
   Returns 1 if it worked, 0 if it failed. */
int save_report(const Index *idx, const char *path)
{
    FILE *fp;

    /* STEP 1: No file name given? Use a default. */
    if (path == NULL || path[0] == '\0') {
        path = "report.txt";
    }

    /* STEP 2: Open for writing (w creates overwrites).
               fopen returns null if it fails. */
    fp = fopen(path, "w");
    if (fp == NULL) {
        return 0;
    }

    /* STEP 3: title, then the same four sections as the screen. */
    fprintf(fp, "Document Search Engine - Report\n");
    fprintf(fp, "================================\n\n");

    write_collection_stats(fp, idx);
    write_document_stats(fp, idx);
    write_index_stats(fp, idx);
    write_top_terms(fp, idx, 10);

    /* STEP 4: Close the file. This also makes sure everything is saved. */
    fclose(fp);
    return 1;
}

