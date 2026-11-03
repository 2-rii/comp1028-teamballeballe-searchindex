#include<stdio.h>
#include<string.h>
#include<dirent.h>
void fileloader(){
    opendir("documents")
}

void documentReader(FILE file){
    char line[1024];
    if (file==NULL){
        perror("Failed to read file");
        return 1;
    }
    else{
        while((fgets(line,sizeof(line),file))!=NULL){
            printf("%s",line);   

        }
    }
}