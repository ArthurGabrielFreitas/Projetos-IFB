//Função que recebe 3 notas e uma letra e calcula uma média dependendo da letra

float media(float nota1, float nota2, float nota3, char letra)
{
    switch(letra)
    {
    case 'A':
        return ((nota1+nota2+nota3)/3);

    case 'P':
        return ((nota1*5 + nota2*3 + nota3*2)/10);

    case 'H':
        return (3/(1/nota1 + 1/nota2 + 1/nota3));
    }
}
