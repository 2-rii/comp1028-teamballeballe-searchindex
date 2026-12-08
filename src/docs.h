 // Document Processing Index File
 // Author: Muhammad Raza



#ifndef DOCS_H
#define DOCS_H

#include "index.h"

int addDoc(Document **docs, int *count, int *space, const char *name);
void assignIds(Document *docs, int count);
int fileloader(const char *dir, Document **docs_out); //Added later, const char means it just cannot be changed.

#endif