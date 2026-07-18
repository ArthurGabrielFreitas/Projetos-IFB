#include <stdio.h>

int lerNumero();

int primo(int valor);

void imprime(int valor, int p);


int main()
{
    int a;
    a=lerNumero();
    imprime(a,primo(a));
}


int lerNumero()
{
    int valor;
    printf("Digite um numero: ");
    scanf("%d", &valor);
    return valor;
}


int primo(int valor)
{
    int i, p=1;
    for(i=2; i<valor; i++)
        if(valor%i==0)
        {
            p=0;
        }
    return p;
}


void imprime(int valor, int p)
{
    if(p==1)
        printf("\n%d e primo", valor);
    else
        printf("\n%d nao e primo", valor);
}
