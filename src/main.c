// Main() of Processor
// Author: Muhammad Raza


#include <stdio.h>
#include "index.h"
#include <stdlib.h>

void run_menu();
extern Index g_index;

int main() {
    run_menu();
    free_nodes(g_index.terms); //free every single word and its posting
    free(g_index.docs); //free the document array from the loader
    return 0;
}
