#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 2

int mod26(int x)
{
    x %= 26;
    if(x < 0)
        x += 26;
    return x;
}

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

    if(j % 2 != 0)
        output[j++] = 'X';

    output[j] = '\0';
}

void encrypt(char text[], int key[2][2])
{
    int i;

    printf("\nEncrypted Text : ");

    for(i = 0; text[i] != '\0'; i += 2)
    {
        int a = text[i] - 'A';
        int b = text[i + 1] - 'A';

        int c1 = mod26(key[0][0]*a + key[0][1]*b);
        int c2 = mod26(key[1][0]*a + key[1][1]*b);

        printf("%c%c", c1 + 'A', c2 + 'A');
    }

    printf("\n");
}

int determinant(int key[2][2])
{
    return mod26(key[0][0]*key[1][1] - key[0][1]*key[1][0]);
}

int inverseModulo(int d)
{
    int i;

    for(i = 1; i < 26; i++)
    {
        if((d*i)%26 == 1)
            return i;
    }

    return -1;
}

void decrypt(char text[], int key[2][2])
{
    int det = determinant(key);
    int invDet = inverseModulo(det);

    if(invDet == -1)
    {
        printf("\nKey Matrix is NOT invertible.\n");
        return;
    }

    int invKey[2][2];

    invKey[0][0] = mod26(invDet * key[1][1]);
    invKey[0][1] = mod26(invDet * (-key[0][1]));
    invKey[1][0] = mod26(invDet * (-key[1][0]));
    invKey[1][1] = mod26(invDet * key[0][0]);

    printf("\nDecrypted Text : ");

    int i;

    for(i = 0; text[i] != '\0'; i += 2)
    {
        int a = text[i]-'A';
        int b = text[i+1]-'A';

        int p1 = mod26(invKey[0][0]*a + invKey[0][1]*b);
        int p2 = mod26(invKey[1][0]*a + invKey[1][1]*b);

        printf("%c%c", p1+'A', p2+'A');
    }

    printf("\n");
}

int main()
{
    char input[500];
    char prepared[500];
    char cipher[500];

    int key[2][2];

    printf("===== HILL CIPHER =====\n");

    printf("\nEnter Plain Text : ");
    fgets(input,sizeof(input),stdin);

    prepareText(input,prepared);

    printf("\nEnter 2x2 Key Matrix\n");

    printf("K11 : ");
    scanf("%d",&key[0][0]);

    printf("K12 : ");
    scanf("%d",&key[0][1]);

    printf("K21 : ");
    scanf("%d",&key[1][0]);

    printf("K22 : ");
    scanf("%d",&key[1][1]);

    int i,j=0;

    for(i=0;prepared[i]!='\0';i+=2)
    {
        int a=prepared[i]-'A';
        int b=prepared[i+1]-'A';

        cipher[j++]=mod26(key[0][0]*a+key[0][1]*b)+'A';
        cipher[j++]=mod26(key[1][0]*a+key[1][1]*b)+'A';
    }

    cipher[j]='\0';

    printf("\nPrepared Plain Text : %s\n",prepared);

    encrypt(prepared,key);

    decrypt(cipher,key);

    return 0;
}