#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "BibConio.h"

int Menu(char *op[],int qtd, int cor)
{
    textcolor(cor);
    int i, r;
    for(i=0; i<qtd; i++)
    {
        printf("(%d) - %s\n", i+1, op[i]);
    }
    printf("\n%s", op[i]);
    scanf("%d", &r);
    return (r);
}
