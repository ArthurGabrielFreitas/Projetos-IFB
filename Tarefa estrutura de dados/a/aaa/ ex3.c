/*#include <stdio.h>

char situacao(float p1, float p2, float p3, int faltas, int aulas, float *media);

int main(){

    int i, faltas, aulas;
    float nota[3], media;
    char conceito;
    for(i=0;i<3;i++){
        printf("Digite a nota %d do aluno: ", i+1);
        scanf("%f", &nota[i]);
    }
    printf("Digite a quantidade de faltas do aluno: ");
    scanf("%d", &faltas);
    printf("Digite a quantidade total de aulas: ");
    scanf("%d", &aulas);

    conceito = situacao(nota[0], nota[1], nota[2], faltas, aulas, &media);

    printf("Média: %.1f\n", media);

    if(conceito == 'A')
        printf("APROVADO");
    else if(conceito == 'R')
        printf("REPROVADO");
    else if(conceito == 'F')
        printf("REPROVADO POR FALTAS");
}

char situacao(float p1, float p2, float p3, int faltas, int aulas, float *media){
    float relacao;
    relacao = (float)faltas/aulas;
    *media = (p1+p2+p3)/3;
    if(relacao>0.25)
        return 'F';
    else if(*media>=6.0)
        return 'A';
    else return 'R';
}*/
