//Função que recebe um valor e mostra na tela sua tabuada

void tabuada(int N)
{
    int i;
    for(i=1; i<=N; i++)
    {
        printf("%d x %d = %d\n", i, N, i*N);
    }
}
