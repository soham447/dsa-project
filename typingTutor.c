#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LENGTH 45
#define N 26 * 26
#define numberOfWords 10

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Hash table
node *table[N] = {0};
void update_table(unsigned int hash, const char *word);

// Hashes word to a number
unsigned int hash(const char *word)
{
    if (strlen(word) > 1)
    {
        return (toupper(word[0]) - 'A') * 26 + toupper(word[1]) - 'A';
    }
    unsigned int num = (toupper(word[0]) - 'A') * 26;
    return num;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(void)
{
    // load dictionary
    FILE *loadedDictionary = fopen("words_alpha.txt", "r");
    if (loadedDictionary == NULL)
    {
        return false;
    }

    // extract words from loaded dictionary
    char *buffer = calloc(1, LENGTH + 1);
    while (fscanf(loadedDictionary, "%s", buffer) != EOF)
    {
        update_table(hash(buffer), buffer);
    }
    free(buffer);
    fclose(loadedDictionary);
    return true;
}

// updates table
void update_table(unsigned int hash, const char *word)
{
    if (table[hash] == NULL)
    {
        table[hash] = calloc(1, sizeof(node));
        strcpy(table[hash]->word, word);
        table[hash]->next = calloc(1, sizeof(node));
    }
    else
    {
        // call rext node until NULL
        node *temp = table[hash]->next;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        strcpy(temp->word, word);
        temp->next = calloc(1, sizeof(node));
    }
    return;
}

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    if (strlen(word) == 0)
    {
        return false;
    }
    unsigned int hash1 = hash(word);
    if (table[hash1] == NULL)
    {
        return false;
    }
    if (strcasecmp((table[hash1]->word), word) == 0)
    {
        return true;
    }
    else
    {
        node *temp = table[hash1]->next;
        while (!(temp == NULL))
        {
            if (strcasecmp((temp->word), word) == 0)
            {
                return true;
            }
            temp = temp->next;
        }
    }
    return false;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // free lists
    for (int i = 0; i < N; i++)
    {
        if (table[i] == NULL)
        {
            continue;
        }
        node *temp = table[i]->next;
        free(table[i]);
        while (temp != NULL)
        {
            node *temp2 = temp;
            temp = temp->next;
            free(temp2);
        }
        free(temp);
    }
    return true;
}

int randomText(void)
{
    int randomStringSize = 0;
    // random number generator
    srand((unsigned int)time(NULL));

    for (int i = 0; i < numberOfWords; i++)
    {
        node *temp = NULL;

        while (temp == NULL)
        {
            int num = rand() % (N);
            temp = table[num];
        }

        char *word = calloc(LENGTH, 1);
        strcpy(word, temp->word);
        int steps = rand() % 200;

        for (int j = 0; j < steps && temp->next->next != NULL; j++)
        {
            temp = temp->next;
            strcpy(word, temp->word);
        }
        printf("%s ", word);
        randomStringSize += strlen(word);
        free(word);
    }
    printf("\n\n");
    return randomStringSize;
}

int main(void)
{
    load();
    printf("\033[0;33m\nRetype the text and press enter when done:\033[0m\n"); // Red text

    int sizeOfString = randomText();
    char *inputString = calloc(200, 1);

    int startTime = clock();
    fgets(inputString, 200, stdin);
    int endTime = clock();

    // check spelling
    printf("\033[0;31m\nMisspelled Words:\033[0m\n"); // Red text
    int words = 0;
    int misspelled = 0;
    int index = 0;
    int inputIndex = 0;
    char c = inputString[inputIndex++];
    char word[LENGTH] = {0};
    while (true)
    {
        if (c == '\0')
        {
            break;
        }
        if (!(isspace(c) || isalpha(c)))
        {
            c = inputString[inputIndex++];
            continue;
        }
        if (isspace(c))
        {
            words++;
            word[index] = '\0';
            if (check(word))
            {
                index = 0;
                c = inputString[inputIndex++];
                continue;
            }
            else
            {
                if (word[0] != '\0')
                {
                    printf("%s, ", word);
                }
                misspelled++;
                index = 0;
                c = inputString[inputIndex++];
                continue;
            }
        }
        else
        {
            word[index++] = c;
        }
        c = inputString[inputIndex++];
    }
    // end spell check

    // typing speed
    float speed = 60 * ((float)(words - misspelled) / ((float)(endTime - startTime) / CLOCKS_PER_SEC));
    printf("\033[0;32m\nTyping Speed:\033[0m %0.2f WPM", speed);

    // accuracy
    printf("\033[0;32m\nAccuracy    : \033[0m%0.2f %%", 100 * ((float)(words - misspelled) / words));

    free(inputString);
    unload();
    return 0;
}
