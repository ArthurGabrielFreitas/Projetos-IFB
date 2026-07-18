#include <stdio.h>
#include <stdlib.h>
#include <string.h>

main()
{
    char palavra1[30], palavra2[30];
    printf("Digite uma string: ");
    gets(palavra1);
    printf("Digite outra string: ");
    gets(palavra2);
    printf("Primeira string: ");
    puts(palavra1);
    printf("Segunda string: ");
    puts(palavra2);
    printf("A segunda letra de cada string e:\n");
    printf("\t%c\t\t%c\n", palavra1[1], palavra2[1]);
}
