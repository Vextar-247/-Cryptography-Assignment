#include <stdio.h>
#include <string.h>
#include <ctype.h>

void prepareText(char input[], char output[])
{
    int i, j = 0;

    for(i = 0; input[i] != '\0'; i++)
    {
        if(isalpha(input[i]))
        {
            output[j++] = toupper(input[i]);
        }
    }

    output[j] = '\0';
}

void encrypt(char text[], char key[])
{
    int i, j = 0;
    int len = strlen(key);

    printf("\nEncrypted Text : ");

    for(i = 0; text[i] != '\0'; i++)
    {
        char c = ((text[i]-'A') + (toupper(key[j])- 'A')) % 26 + 'A';
        printf("%c", c);

        j++;
        if(j == len)
            j = 0;
    }

    printf("\n");
}

void decrypt(char text[], char key[])
{
    int i, j = 0;
    int len = strlen(key);

    printf("\nDecrypted Text : ");

    for(i = 0; text[i] != '\0'; i++)
    {
        char c = ((text[i]-'A') - (toupper(key[j])-'A') + 26) % 26 + 'A';
        printf("%c", c);

        j++;
        if(j == len)
            j = 0;
    }

    printf("\n");
}

int main()
{
    char input[500], text[500], key[100], cipher[500];
    int i, j = 0;
    int len;

    printf("===== VIGENERE CIPHER =====\n");

    printf("Enter Plain Text : ");
    fgets(input, sizeof(input), stdin);

    prepareText(input, text);

    printf("Enter Key : ");
    scanf("%s", key);

    len = strlen(key);

    for(i = 0; text[i] != '\0'; i++)
    {
        cipher[i] = ((text[i]-'A') + (toupper(key[j])- 'A')) % 26 + 'A';

        j++;
        if(j == len)
            j = 0;
    }

    cipher[i] = '\0';

    encrypt(text, key);
    decrypt(cipher, key);

    return 0;
}