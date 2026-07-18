#include <stdio.h>

int ordem(int *a, int *b, int *c)
{
    int aux1=*a, aux2=*b, aux3=*c;
    if(aux1<aux2 && aux1<aux3)
    {
        if(aux3<aux2)
        {
            *b=aux3;
            *c=aux2;
        }
    }
    else if(aux2<aux1 && aux2<aux3)
    {
        *a=aux2;
        if(aux1<aux3)
        {
            *b=aux1;
            *c=aux3;
        }
        else
        {
            *b=aux2;
            *c=aux3;
        }
    }
    else if(aux1<aux2)
    {
        *a=aux3;
        *b=aux1;
        *c=aux2;
    }
    else
    {
        *a=aux3;
        *b=aux2;
        *c=aux1;
    }
}
main(){
    int a=756, b=3866, c=43;
    printf("Ordem original: %d %d %d\n", a, b, c);
    ordem(&a, &b, &c);
    printf("Ordem crescente: %d %d %d", a, b, c);
}
