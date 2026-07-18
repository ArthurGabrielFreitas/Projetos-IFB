#include <stdio.h>//Lê uma palavra e imprime invertida
#include <stdlib.h>
#include <strings.h>

int main()
{
    int i, tam;
    char palavra[50], aux[50];
    printf("Digite uma palavra: \n");
    gets(palavra);
    tam=strlen(palavra);
    for(i=0;i<tam;i++)
        aux[i]=palavra[tam-i-1];
    aux[i]='\0';
    puts(aux);
    return 0;
}
