#include <stdio.h>

int main()
{
    int a, n;
    float notas[7][5], maior=1000, media[7], mediageral=0;
    for(a=0;a<7;a++){
        printf("  Aluno %d\n", a+1);
        for(n=0;n<5;n++){
            printf("Digite a nota %d: ", n+1);
            scanf("%f", &notas[a][n]);
    }
    }


    for(a=0;a<7;a++){
    for(n=0;n<5;n++){
    if(notas[a][n]<maior) maior=notas[a][n];
    }
    printf("\nMenor nota: %.2f\n\n", maior);
    }


    for(a=0;a<7;a++){
    printf("Media do aluno %d: ", a+1);
    for(n=0, media[a]=0;n<5;n++){
    media[a]+=notas[a][n];
    }
    printf("%.2f\n\n", media[a]/5);
    }


    for(a=0;a<7;a++){
        mediageral+=media[a];
    }
    mediageral/=7;
    printf("Media geral: %.2f\n", mediageral);
}
