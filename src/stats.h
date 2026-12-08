// Statistics and Reporting Index File
// Author: Muhammad Raza


#ifndef STATS_H
#define STATS_H

#include <stdio.h>
#include "index.h"

void write_collection_stats(FILE *out, const Index *idx);
void write_document_stats(FILE *out, const Index *idx);
void write_index_stats(FILE *out, const Index *idx);
void write_top_terms(FILE *out, const Index *idx, int n);
void show_statistics(const Index *idx);
int save_report(const Index *idx, const char *path);

#endif