#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct fileMetadata { //This struct contains the document id, the frequency of the word in the document and its next pointer to be used in node.
    int doc_id;
    int freq;
    struct fileMetadata *next;
} fileMetadata;

typedef struct Node {  //This struct contains a "string", its metadata, and the next node pointer.
    char *word;
    fileMetadata *file;
    struct Node *next;
} Node;

int save_index(Node *invIndhead, const char *filename){
    FILE *file= fopen(filename, "w");
    if (file==NULL){
        return -1;
    }
    fprintf(file,"%s\n","INDEXFILE\n");
    for (Node *current=invIndhead; current!=NULL; current=current->next){   //Will be written in the format: word totalCount docID count docId count
        int count = 0;
        for (fileMetadata *data = current->file; data != NULL; data = data->next){
        count++;
        }
        fprintf(file,"%s %d", current->word, count);
        for(fileMetadata *innerCurrent=current->file; innerCurrent!=NULL; innerCurrent=innerCurrent->next){
            fprintf(file," %d %d", innerCurrent->doc_id, innerCurrent->freq);
        }
        fprintf(file,"\n");
    } 
    fclose(file);
    return 0;
}