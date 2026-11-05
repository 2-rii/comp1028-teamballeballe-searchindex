#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<dirent.h>
void fileloader(){  // this function will read all the .txt files in the documents folder
    DIR *folder;  // this represents an open folder
    struct dirent *entry;  // this holds the file name while looping
    FILE *file; // represents the file being read
    char path[1000]; // stores the path of a file
    char filecontent[1000]; // holds a line of text from the file

    folder = opendir("documents"); // opens the folder called "documents"
    if (folder == NULL) { // checks if the folder failed to open
        printf("this folder cannot be opened\n");
        return;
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

            }
        }
    } closedir(folder); // closes the folder...


}
