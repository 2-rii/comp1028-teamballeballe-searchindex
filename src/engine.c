// Engine of Processor
// Author: Muhammad Raza

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "index.h"
#include "docs.h"
#include "tokenizer.h"

Index g_index= {NULL, NULL, 0}; //Uses my predefined Index struct
char g_folder[256]= "documents"; //refers to the folder that holds all of our corpus and documents and whatnot

void rebuild_doc_counts(){ //Used to calculate the words per book for stats table
    for(int docu=0 ; docu < g_index.docCount ; docu++){ //Loop through all the documents in the index/corpus we have and set values to 0 (reset, to refresh the data)
        g_index.docs[docu].total_terms=0;
        g_index.docs[docu].unique_terms=0;
    }

    for(Node *node = g_index.terms ; node!=NULL ; node=node->next){//Now, we loop through every word, and then every book that it is present in
        for(fileMetadata *file= node->file ; file !=NULL ; file=file->next){ //Take the word, then go thru all the files its in
            if (file->doc_id < 0 || file->doc_id >= g_index.docCount){ //If docId is less than 0 (for whatever edge cased reason) or if it is exceeding how many documents the index already has (for whatever reason), simply continue for now
                continue;
            }
            else{
                g_index.docs[file->doc_id].total_terms+=file->freq; // In the index, for the specific doc (using its docId), total up the terms by adding its frequency from the filemetadata structure
                g_index.docs[file->doc_id].unique_terms+=1; //For each term we increment the unique terms by 1
            }
        }

    }
}

int load_collection(const char *folder){
    free_nodes(g_index.terms); //Rebuilding a collection, so we first free the old index's data with the words and whatnot
    g_index.terms=NULL;

    free(g_index.docs); //Same concept as the terms
    g_index.docCount=fileloader(folder,&g_index.docs); //Basically, scan the folder, and fils the docs section with all the filenames, whilst returning how many it found.
    strcpy(g_folder,folder); //Copy the folder to g_folder
    return g_index.docCount; //Return how many documents are loaded as a part of the collection.
}

int build_index(){
    char word[64]; //Using a variable to store a word (like we did in Inverted Index)

    free_nodes(g_index.terms); //Destroy and NULL the linked list before reinitialization
    g_index.terms=NULL;

    for(int docu=0 ; docu<g_index.docCount; docu++){
        char path[600]; //Arbritary large value since a path usually wont be VERY huge
        snprintf(path, sizeof(path), "%s/%s", g_folder, g_index.docs[docu].filename); //We will do the folder later, but for now, this will help us build the full path/address of the corpus. Docu is the docuID also.

        FILE *fileP=fopen(path,"r"); //opens the specific file from its path (we built the path because it may differ sometimes)
        if (fileP==NULL){ //Standard NULL condition checking, just move on and ignore if it happens (instead of doing eg. a break)
            continue;
        }

        while (fscanf(fileP, "%63s", word) ==1 ){ //Keep reading as long as its reading a valid word (unless its not, then exit the loop)
            to_lowercase(word);
            replace_punctuation(word);
            for (char *chunk=strtok(word," ");chunk!=NULL;chunk=strtok(NULL," ")){ //For each chunk of a word, cuz it could be for example, don t , loop thru each of the chunk of the word until NULL (direct lecture application))
                if (!is_stopword(chunk)){ //If its not a stopword then add it to the index.
                    add_word(&g_index.terms,chunk,docu);
                }
            }
        }
        fclose(fileP);
    }
    rebuild_doc_counts(); //Now that we built the index, we calculate the words per book.
    return g_index.docCount>0; //If its more than 0, then the index is valid and can process (for future error checking.)

}