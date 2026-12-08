// Document Processor
// Author: Ammar Ali Farooqi

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<dirent.h>
#include "docs.h"


// variables/pointers :

//Document is a type which hold a unique ID and filename 
// docs is the array of documents 
// count is the number of documents that would  be stored
// name is the filename of the document to be added
// space is the space in the array itself
// filecontent stores the content of the file that gets printed


int addDoc(Document **docs, int *count, int *space, const char *name){ //stores a new document in the array
    if (*count == *space) { //this adds space to the array if it is full
        int newspace = (*space == 0) ? 16 : *space * 2;  // if space is 0 then it starts at 16, and then doubles the current space if not 0.
        Document *tmp = realloc(*docs, newspace * sizeof(Document)); //newspace is how many documents should fit ,after space has been increased, realloc sort of asks for a bigger memory and saves the address in tmp
        if (tmp == NULL) {  //no more memory is left in the computer
            printf("out of memory\n"); //prints and tells the user no more memory is left
            return 0;
        }
        *docs = tmp; //points to the newer block of memory after the realloc function, into docs 
        *space = newspace; // remembers how much space the array now has
    }
    strncpy((*docs)[*count].filename, name, sizeof((*docs)[*count].filename) - 1); //the file name is saved 
    (*docs)[*count].filename[sizeof((*docs)[*count].filename) - 1] = '\0'; //makes sure the file ends in \0 to avoid a run on
    (*count)++; //continues to the next file
    return 1;
}

int compareDoc(const void *a, const void *b){ //decides which document is first
    const Document *d1 = (const Document *)a; // the first document is given a generic pointer
    const Document *d2 = (const Document *)b; // second is also given a generic pointer
    return strcmp(d1->filename, d2->filename); // compares the two file names in alphabetical order
}
void assignIds(Document *docs, int count){ //this function orders the documents first and then numbers them
    if (count > 0) //star   ts sorting when there is atleast one document
        qsort(docs, count, sizeof(Document), compareDoc); //sorts the documents by file name
    for (int i = 0; i < count; i++) //loops through all docs
        docs[i].id = i; // the doc ID is the position in the array of the document
}

int read_file(const char *dir, const char *name){ //reads the file, prints the name of the file and read the file contents line by line and prints the line
    FILE *file; // represents the file being read
    char path[1000]; // stores the path of a file

    snprintf(path, sizeof(path), "%s/%s", dir, name); // builds the path of the file which is held in 'path'. Amended later by raza to go around the old hardcoded value.
    file = fopen(path, "r");  // opens the file for reading 

    if (file != NULL){  //  makes sure the file opened successfully, if not then it gives a NULL
        fclose(file); //closes file
        return 1;
    }
    return 0;
}

int fileloader(const char *dir, Document **docs_out){   // this function will read all the .txt files in the documents folder
    DIR *folder;  // this represents an open folder
    struct dirent *entry;  // this holds the file name while looping

    Document *docs = NULL;
    int count = 0;          // how many documents stored so far
    int space = 0;       // space the array has to store documents
    *docs_out = NULL;

    folder = opendir(dir); // opens the folder called "documents"
    if (folder == NULL) { // checks if the folder failed to open
        printf("this folder cannot be opened\n");
        return 0;
    }
    while ((entry = readdir(folder)) != NULL){ // goes through every single item in the folder
        if (strstr(entry->d_name, ".txt") != NULL){ // checks if it is .txt and  continues if it is
            if (read_file(dir, entry->d_name)){  // CHANGED: reading is now done by read_file()
                if (!addDoc(&docs, &count, &space, entry->d_name))  // CHANGED: storing is now done by add_document()
                    break;
            }
        }
    } closedir(folder); // closes the folder

    assignIds(docs, count); //sorts by file name and give every document an ID
    *docs_out = docs;  // sends the list of documents back
    return count;  // tells how many documents there are
}

// to do later:
// edit certain function names or variable based off the tokenizer by azaan and ayaan, and the inverted index, or edit them in those files
// store the contents of the file so the user can view it but it doesnt print out, bcs later with too many files the console may crash