//Função que recebe a média final de um aluno e retorna seu conceito

char conceito(float nota)
{
    if(nota<5)
        return 'D';
    if(nota>=5 && nota<7)
        return 'C';
    if(nota>=7 && nota<9)
        return 'B';
    if(nota>=9)
        return 'A';
}
