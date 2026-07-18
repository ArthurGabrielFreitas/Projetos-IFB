//Função que recebe 3 parâmetros e os retorna em ordem crescente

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
