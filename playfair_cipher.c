#include <stdio.h>
#include <string.h>
#include <ctype.h>

char keyTable[5][5];

void generateKeyTable(char key[])
{
    int used[26] = {0};
    int i, j = 0, k = 0;

    used['J' - 'A'] = 1;

    for(i = 0; key[i]; i++)
    {
        char c = toupper(key[i]);
        if(c == 'J') c = 'I';

        if(isalpha(c) && !used[c - 'A'])
        {
            keyTable[j][k++] = c;
            used[c - 'A'] = 1;

            if(k == 5)
            {
                j++;
                k = 0;
            }
        }
    }

    for(i = 0; i < 26; i++)
    {
        if(!used[i])
        {
            keyTable[j][k++] = i + 'A';

            if(k == 5)
            {
                j++;
                k = 0;
            }
        }
    }
}

void findPosition(char c, int *row, int *col)
{
    if(c == 'J') c = 'I';

    for(int i = 0; i < 5; i++)
        for(int j = 0; j < 5; j++)
            if(keyTable[i][j] == c)
            {
                *row = i;
                *col = j;
                return;
            }
}

void prepareText(char input[], char output[])
{
    int i, j = 0;

    for(i = 0; input[i]; i++)
        if(isalpha(input[i]))
        {
            output[j++] = toupper(input[i]);
        }

    output[j] = '\0';

    char temp[500];
    int k = 0;

    for(i = 0; output[i]; i++)
    {
        temp[k++] = output[i];

        if(output[i] == output[i + 1])
            temp[k++] = 'X';
    }

    if(k % 2 != 0)
        temp[k++] = 'X';

    temp[k] = '\0';

    strcpy(output, temp);
}

void encrypt(char text[])
{
    int r1, c1, r2, c2;

    printf("\nEncrypted Text : ");

    for(int i = 0; text[i]; i += 2)
    {
        findPosition(text[i], &r1, &c1);
        findPosition(text[i + 1], &r2, &c2);

        if(r1 == r2)
        {
            printf("%c%c",
                   keyTable[r1][(c1 + 1) % 5],
                   keyTable[r2][(c2 + 1) % 5]);
        }
        else if(c1 == c2)
        {
            printf("%c%c",
                   keyTable[(r1 + 1) % 5][c1],
                   keyTable[(r2 + 1) % 5][c2]);
        }
        else
        {
            printf("%c%c",
                   keyTable[r1][c2],
                   keyTable[r2][c1]);
        }
    }

    printf("\n");
}

int main()
{
    char key[100], text[500];

    printf("===== PLAYFAIR CIPHER =====\n");

    printf("Enter Key : ");
    fgets(key, sizeof(key), stdin);

    printf("Enter Plain Text : ");
    fgets(text, sizeof(text), stdin);

    generateKeyTable(key);
    prepareText(text, text);

    printf("\nPrepared Text : %s\n", text);

    encrypt(text);

    return 0;
}