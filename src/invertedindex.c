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

Node *find_word(Node *head, const char *word) { //What this function essentially does is:
    Node *current = head;                        //This is the current node, which is obviously the head when finding
    while (current != NULL) {                   //If the current is not an empty node, 
        if (strcmp(current->word, word) == 0)   //Then compare the current's word (in the struct) w/ the word. strcmp returns 0 when true so cannot be anything else
            return current;             //It returns the current node if words match        
        current = current->next;        // if it doesn't then well, move onto the next node, essentially a slow walk.          
    }
    return NULL;                      //Return NULL overall if the current itself is NULL.       
}

Node *create_node(const char *word) {  //We are now writing a create_node function to create one if it already doesn't exist (for words)
    Node *n = malloc(sizeof(Node)); //Malloc will allocate the size for a singular node
    if (n == NULL){
        return NULL;
    } //If the malloc fails, then NULL is returned.
    n->word = malloc(strlen(word) + 1); //n (the node)'s word memory is also allocated
    if (n->word == NULL) { //Again, if it fails, then NULL, and free the entire node. Return NULL also (for later error checking)
        free(n);
        return NULL;
    }
    strcpy(n->word, word); //If all is well, copy the word parameter into the node's word.
    n->file = NULL; //Default because head node does not have a nextFile or a nextNode yet. Return the node then.
    n->next = NULL;
    return n;
}

fileMetadata *find_file(Node *n, int doc_id) { //Basically, trail down the word with a second linked list to find if the file is there
    fileMetadata *fd = n->file;  //Here, the file reference initially is the first file the head of the node is pointing to
    while (fd != NULL) {  //Works as long as the file isn't NULL/invalid
        if (fd->doc_id == doc_id)  //Then if docID's don't match, move to next file, else return that file reference.
            return fd;
        fd = fd->next;
    }
    return NULL;
}

fileMetadata *create_fileReference(int doc_id) { //Function to create a file VARIABLE, not the file itself.
    fileMetadata *fd = malloc(sizeof(fileMetadata)); //Allocate memory for fl(like before). It is assigned the size of the fileMetadata because it hold's the file's MD, not the entire file itself...
    if (fd == NULL){
        return NULL;
    } //Again, error checking.
    fd->doc_id = doc_id; //Assign docID to the file MD, initalize w/1 and initalize next with NULL.
    fd->freq = 1;
    fd->next = NULL;
    return fd;
}

int add_word(Node **head, const char *word, int doc_id){ //This function is the most tedious one, and basically just combines what the previous functions to create a functional word adder.
    if (find_word(*head,word) != NULL){ //find the word, and make sure it's not NULL, else go to the else statement.
        Node *foundNode=find_word(*head,word); //Assign to variable (will refactor later.)
        fileMetadata *foundData=find_file(foundNode,doc_id); //find the file (if it exists) for where the word may be present.
        if (foundData != NULL){ //If found, increment counter by one.
            foundData->freq++;
        }
        else{
            fileMetadata *fR= create_fileReference(doc_id); //Else, will have to make a new file ref w the DocID.
            if (fR!=NULL){ //Standard error checking, followed by assigning fR's next to the file stored in foundNode. Basically, the new record will point to the the old first record, then the word's file pointer moves to the new record.
                fR->next=foundNode->file;
                foundNode->file= fR;
            }
            else{
                return -1;
            }
        }
    }
    else{
        Node *newNode=create_node(word); //If cannot find word, create the node
        if (newNode==NULL){ //Standard error checking.
            return -1;
        }
        fileMetadata *fR = create_fileReference (doc_id); //Create the file ref. If erroneous, free the pointers and end it there (to prevent leaks) by returning -1
        if (fR==NULL){
            free(newNode->word);
            free(newNode);
            return -1;
        }
        newNode->file = fR; //If file created, and word successfully added, then the newNode becomes the head, and the old head becomes the head's next node.
        newNode->next = *head;
        *head = newNode;
    }
    return 0;
}

void free_nodes(Node *head){ //This function will be called at the end of the main's main to free the nodes to prevent leakage
    Node *current=head; //First current is head, and checked until it is NULL
    while (current!= NULL){
        Node *nextWord= current->next; //Next word is assigned
        fileMetadata *fD = current->file; //Current's file location is determined.

        while (fD!=NULL){ //First fD is file "current". Checked until it is NULL.
            fileMetadata *nextFile = fD->next; //Next file is assigned
            free(fD); //Free the file location (second trail down)
            fD= nextFile; //Fd is now assigned to the next file location
        }
        free(current->word); //Now, free the current the node's data (word)
        free(current); //Then free, the node itself. Now the node and its dependents are gone. The next statement assigns the next one as the current now.
        current=nextWord;
    }
}



