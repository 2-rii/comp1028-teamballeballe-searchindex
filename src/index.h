// Inverted Index index file
// Author: Muhammad Raza



#ifndef INDEX_H
#define INDEX_H

typedef struct fileMetadata {
    int doc_id;
    int freq;
    struct fileMetadata *next;
} fileMetadata;

typedef struct Node {
    char *word;
    fileMetadata *file;
    struct Node *next;
} Node;

typedef struct {
    int id;
    char filename[256];
    int total_terms;
    int unique_terms;
} Document;

typedef struct {// bundles everything the stats code needs, attempt at centralization
    Node *terms;
    Document *docs;
    int docCount;
} Index;

Node *find_word(Node *head, const char *word);
Node *create_node(const char *word);
fileMetadata *find_file(Node *n, int doc_id);
fileMetadata *create_fileReference(int doc_id);
int add_word(Node **head, const char *word, int doc_id);
void free_nodes(Node *head);
int save_index(Node *invIndhead, const char *filename);
int load_index(Node **head, const char *filename);

#endif