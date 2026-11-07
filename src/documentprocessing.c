#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<dirent.h>

typedef struct {
    int id;  // unique document ID
    char filename[256];  // name of the file
} Document;


int fileloader(Document **docs_out){   // this function will read all the .txt files in the documents folder
    DIR *folder;  // this represents an open folder
    struct dirent *entry;  // this holds the file name while looping
    FILE *file; // represents the file being read
    char path[1000]; // stores the path of a file
    char filecontent[1000]; // holds a line of text from the file

    Document *docs = NULL;
    int count = 0;          // how many documents stored so far
    int space = 0;       // space the array has to store documents
    *docs_out = NULL;

    folder = opendir("documents"); // opens the folder called "documents"
    if (folder == NULL) { // checks if the folder failed to open
        printf("this folder cannot be opened\n");
        return 0;
    }
    while ((entry = readdir(folder)) != NULL){ // goes through every single item in the folder
        if (strstr(entry->d_name, ".txt") != NULL){ // checks if it is .txt and  continues if it is
            snprintf(path, sizeof(path), "documents/%s", entry->d_name); // builds the path of the file which is held in 'path'
            file = fopen(path, "r");  // opens the file for reading 

            if (file != NULL){  //  makes surre file opened successfully
                printf("\nReading: %s\n", entry->d_name); // shows which file is being read
                
                while (fgets(filecontent, sizeof(filecontent), file) != NULL) { // reads the file one line at a time
                    printf("%s", filecontent); // prints the line
                }
                fclose(file); //closes file

                if (count == space) { // this function adds space to the array if it is full
                int newspace = (space == 0) ? 16 : space * 2;  // starts at 16 and then doubles
                    Document *tmp = realloc(docs, newspace * sizeof(Document));
                    if (tmp == NULL) {  // no more memory left in the computer
                        printf("out of memory\n");
                        break;
                    }
                    docs = tmp;
                    space = newspace;
                }
                docs[count].id = count; // the ID is the position in thr array of the document
                strncpy(docs[count].filename, entry->d_name, sizeof(docs[count].filename) - 1); //file name is saved 
                docs[count].filename[sizeof(docs[count].filename) - 1] = '\0';
                count++;
            }
        }
    } closedir(folder); // closes the folder

     *docs_out = docs;  // sends the list of documents back
    return count;  // tells how many documents there are 


}
