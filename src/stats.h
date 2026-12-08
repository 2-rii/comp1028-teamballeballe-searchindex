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
void view_document(int id);
void show_statistics();
int save_report(const char *path);

#endif