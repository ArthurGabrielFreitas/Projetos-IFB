#include <stdio.h>
#define tamanho 10

int inverte_vetor(int *v1, int *v2, int n);

void multiplica_escalar(int *v1, int *v2, int x, int n);

int main()
{

    int i, vet1[tamanho], vet2[tamanho], x, maior;

    for(i=0; i<10; i++)
    {
        printf("Digite o elemento %d: ", i+1);
        scanf("%d", &vet1[i]);
    }

    maior = inverte_vetor(vet1, vet2, tamanho);

    printf("Digite um escalar: ");
    scanf("%d", &x);

    multiplica_escalar(vet2, vet1, x, tamanho);

    printf("O maior valor digitado foi: %d\n", maior);

    printf("O vetor resultante é:\n");
    for(i=0; i<10; i++)
    {
        printf("%d ", vet1[i]);
    }

}

int inverte_vetor(int *v1, int *v2, int n)
{

    int i, maior;

    for(i=0; i<n; i++)
    {
        v2[n-i-1] = v1[i];
        if(i == 0)
            maior = v1[i];
        if(v1[i]>maior)
            maior = v1[i];
    }

    return maior;

}

void multiplica_escalar(int *v1, int *v2, int x, int n)
{

    int i;

    for(i=0; i<n; i++)
    {
        v2[i] = v1[i] * x;
    }

}
