#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "BibConio.h"
int main()
{
    char *opcoes[]= {"op1","op2","op3","opcao: "};
    int o;
    o=Menu(opcoes, 3, 14);
    printf("\n%d", o);
    return 0;
}
