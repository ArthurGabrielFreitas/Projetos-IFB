#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

char *nome(char *n)
{
    printf("Digite o nome do candidato: ");
    gets(n);
}

int leritens(int qtdquestoes, int vet[])
{
    int i;
    for(i=0; i<qtdquestoes; i++)
    {
        printf("\nQuestao %d: V ou F? ", i+1);
        if(toupper(getche()) == 86) //ASCII: 86=V 118=v
            vet[i]=1;
        else
            vet[i]=0;
    }
    printf("\n");
    return *vet;
}

int correcao(int gab[], int resp[], int qtdquestoes)
{
    int acertos=0, i;
    for(i=0; i<qtdquestoes; i++)
    {
        if(resp[i]==gab[i])
            acertos++;
    }
    return acertos;
}

float calcnota(int acertos, int qtdquestoes)
{
    float nota;
    nota=(acertos*10.0)/qtdquestoes;
    return nota;
}

char *aprovado(float nota)
{
    if(nota>=7.0)
        return "APROVADO";
    else
        return "REPROVADO";
}

void nomenota(char nome[], float nota)
{
    puts(nome);
    printf("Nota: %.2f. %s\n\n", nota, aprovado(nota));
}

int main()
{
    char n[80];
    nome(n);
    //puts(n);

    int qtdquestoes=5;
    int gabarito[5] = {1,1,1,0,1};  //quantidade de questoes: 5

    int vetresp[5], i;
    printf("\nDigite as respostas do aluno.\nDigite 1 para verdadeiro e 0 para falso\n");
    leritens(qtdquestoes, vetresp);

    for(i=0; i<qtdquestoes; i++)
    {
        printf("\nGabarito %d: ", i+1);
        if(gabarito[i]==1)
            printf("V");
        else
            printf("F");
    }
    printf("\n");


    int acertos;
    acertos=correcao(gabarito,vetresp,qtdquestoes);
    printf("\n\nAcertos: %d", acertos);

    float a;
    a=calcnota(acertos,qtdquestoes);
    printf("\n\nNota do aluno: %.2f\n\n", a);

    nomenota(n,a);

    return 0;
}
