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
    FILE *file= fopen(filename, "w"); //OPens the file for write
    if (file==NULL){  //Error checking, if the file is NULL, then end function and return -1
        return -1;
    }
    fprintf(file,"INDEXFILE\n"); //The top of the file is written with a header, which is INDEXFILE
    for (Node *current=invIndhead; current!=NULL; current=current->next){   //Will be written in the format: word totalCount docID count docId count
        int count = 0; 
        for (fileMetadata *data = current->file; data != NULL; data = data->next){
        count++; //Counts the total amount of times a word appears across all files.
        }
        fprintf(file,"%s %d", current->word, count); //Writes the word, then the count for the initial line
        for(fileMetadata *innerCurrent=current->file; innerCurrent!=NULL; innerCurrent=innerCurrent->next){
            fprintf(file," %d %d", innerCurrent->doc_id, innerCurrent->freq); //Then appends docID count docID count for as long as its there
        }
        fprintf(file,"\n"); //New line for next word, and then close file.
    } 
    fclose(file);
    return 0;
}

int load_index(Node **head, const char *filename){
    FILE *file= fopen(filename, "r");
    if (file==NULL){
        return -1;
    }
    char header[64]; //We know our header will NOT be more than 63 letters.
    if (fscanf(file, "%63s", header) != 1 || strcmp(header, "INDEXFILE") != 0){  //Reads 63 letters off the file's top, into header and then its compared with our static header, which is INDEXFILE to see if it matches, if not, then the wrong file is opened.
        fclose(file); //Obviously, if the wrong file is opened, then close it and return -1 to whatever main function.
        return -1;
    }
    char word[64]; //We also know that a word will usually not be more than 63 letters.
    int count;
    while (fscanf(file, "%63s %d", word, &count)==2){ //Read from the file, if successfully read, it will read 2 things: which is one word (<=63 letters) and a number.
        Node *n = create_node(word);
        if (n==NULL){
            fclose(file);  //Create a node, and if its NULL upon creation, then abort by closing the file and freeing any memory associated w/ the head to prevent leaks
            free_nodes(*head);
            *head=NULL;     
            return -1;
        }
        for (int i=0; i<count; i++){
            int doc_id;
            int freq;
            if (fscanf(file,"%d %d", &doc_id, &freq)!=2){ //Check if there's any cut off in any part of the file, if there is, return an error condition stated below where nodes are freed again, for memory.
                free_nodes(n);
                fclose(file);
                free_nodes(*head);
                *head=NULL;
                return -1;
            }
            fileMetadata *fD= create_fileReference(doc_id); //A file reference is created if the program does not abort to initialize the invertedindex (rebuild)
            if (fD==NULL){
                free_nodes(n); //Same error condition as above.
                fclose(file); 
                free_nodes(*head);
                *head=NULL;
                return -1;
            }
            fD->freq=freq;  //The frequency of which the word appears in in the file is assigned the value of frequency
            fD->next=n->file;  //The next of the fileData is assigned to the next file in the node n.
            n->file=fD; //The node's current file register is assigned the file data. 
        }
        n->next=*head;  //The node's next is then assigned head, and the current node essentially becomes the head node, building the inverted index.
        *head=n;
    }
    fclose(file); //File closed upon no errors.
    return 0;
}
