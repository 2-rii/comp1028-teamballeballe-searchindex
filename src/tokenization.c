/*
*tokenizer.c 
*COMP1028 - Document search engine - tokenization part 


 #include <stdio> /*for printf*/
 #include <ctype.h> /*for tolower*/
 #include <string.h> /*for strtok*/

 #define MAX_TOKEN_LENGTH 50 /* the longest word we will store (49 leters +1 for the '\0' at the end)*/

 #define MAX_TOKENS 1000 /* the most words we will store from one text*/
/*
*point 1: convert text to lowercase 
"Solar" and "solar" must be treated as the same word.
                                                        */
void to_lowercase(char  text[])
{
 int i ;
/* go through every character until we reach the end of the string ('0')*/
    for (i = 0; text[i] != '\0'; i++)
    {               /* tolower() changes 'A' to 'a' . Other character stay the same .
        the (unsigned Char ) part is just a safety rule for the ctype functions.*/
        text[i] = tolower((unsigned char)text[i]);
    }
}


/*                           
 * POINT2 : Handle punctuation 
 * Every chracter that is Not a letter or a number becomes space.
 * *Example: 'Hello, World!' becomes 'Hello World'
 *                                                                   */

 void replace_punctuation(char text[])
{
    int i;
    for (i = 0; text[i] != '\0'; i++)
    {
         /* isalnum() is true for letters (a-z) and digot (0-9).
         The '!' means "not, so this checks for anything else .*/
         if (!isalnum((unsigned char)text[i]))
         {
             text[i] = ' '; /*replace punctuation with space*/
         }
    }
} 


/*
* POINT3: Split the text into words (tokens)
*After point 2, words are separated by spaces, so we cut at the spaces.so we cut at the spaces .
* Each words is saved in the 'tokens' array.
* The function returns the number of words found.
* Example: "Hello World" becomes tokens[0] = "Hello" and tokens[1] = "World" and the function returns 2.
*/
int split_into_tokens(char text[], char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH])
{
    int count =0;

    /* strtok() cuts the text at every space and gives us one word at a time.
    The first call needs the text .*/
    char *token = strtok(text, " ");

    while (token != NULL && count < MAX_TOKENS)
    {
        /* copy the token into the tokens array 
        *strncpy copies at most MAX_WORD_LENGTH - 1 letters , so very long word cannot overflow our array */
        strncpy(tokens[count], token, MAX_TOKEN_LENGTH - 1);

        /* Make sure the word always end with '\0' */
        tokens[count][MAX_TOKEN_LENGTH - 1] = '\0';

        count++;
        /* Later calls use Null , which means "continue with the same text"*/
        token = strtok(NULL, " ");
    }

    return count;
}





        

    






    

