// **********************************************************************
//	Hierarquia3D.cpp
//  Programa de testes de Hierarquia em OpenGL 3D
// **********************************************************************

#include <GL/glut.h>
#include <iostream>

using namespace std;
GLfloat ratio;
GLfloat AngA;
GLfloat AngB;
GLfloat AngC;

GLfloat xA;
GLfloat yA;
GLfloat xB;
GLfloat yB;
GLfloat xC;
GLfloat yC;
bool fazCalculoPonto;

GLfloat AnguloDeVisao;
GLfloat Obs[3];
GLfloat Alvo[3];

// **********************************************************************
//  void init(void)
//		Inicializa os parâmetros globais de OpenGL e do cenário
//
// **********************************************************************
void init(void)
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Fundo de tela preto

    glShadeModel(GL_FLAT);
    // glColorMaterial ( GL_FRONT, GL_AMBIENT_AND_DIFFUSE );
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    Obs[0] = 0;
    Obs[1] = 0;
    Obs[2] = 3;
    Alvo[0] = 0;
    Alvo[1] = 0;
    Alvo[2] = -1;
    AnguloDeVisao = 90;
    AngA = 0;
    AngB = 0;
    AngC = 0;

    xA = -2;
    yA = 0;
    xB = 0;
    yB = 0;
    xC = 2;
    yC = 0;

    fazCalculoPonto = false;
}

// ***********************************************
//  void CalculaPonto(float ptIN[3], float ptOUT[3]) {
//
//  Esta função converte as coordenadas de um ponto IN,
//  dado no Sistema de Referência do Objeto (SRO)
//  para o equivalente OUT, no Sistema de Referência do
//  Universo (SRU), ou seja, aplica as rotações,
//  escalas e translações ao ponto.
// ***********************************************
void CalculaPonto(float ptIN[3], float ptOUT[3])
{

    GLfloat ponto_novo[4];
    GLfloat matriz_gl[4][4];
    int i;

    glGetFloatv(GL_MODELVIEW_MATRIX, &matriz_gl[0][0]);

    for (i = 0; i < 4; i++)
    {
        ponto_novo[i] = matriz_gl[0][i] * ptIN[0] +
                        matriz_gl[1][i] * ptIN[1] +
                        matriz_gl[2][i] * ptIN[2] +
                        matriz_gl[3][i];
    }
    for (i = 0; i < 3; i++)
        ptOUT[i] = ponto_novo[i];
}

// **********************************************************************
//  void PosicUser()
//		Faz o posicinamento do observador no cenário.
//
// **********************************************************************
void PosicUser()
{
    // Set the clipping volume
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(AnguloDeVisao, ratio, 0.01, 200);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(Obs[0], Obs[1], Obs[2], Alvo[0], Alvo[1], Alvo[2], 0.0f, 1.0f, 0.0f);
}

// **********************************************************************
//  void reshape( int w, int h )
//		trata o redimensionamento da janela OpenGL
//
// **********************************************************************
void reshape(int w, int h)
{

    // Prevent a divide by zero, when window is too short
    // (you cant make a window of zero width).
    if (h == 0)
        h = 1;

    ratio = 1.0f * w / h;
    // Reset the coordinate system before modifying
    glMatrixMode(GL_PROJECTION);
    // glLoadIdentity();
    //  Set the viewport to be the entire window
    glViewport(0, 0, w, h);

    PosicUser();
}

// **********************************************************************
//  void DesenhaCubo()
//
//
// **********************************************************************

// **********************************************************************
// void ImprimePosicao(float x, float y, float z) {
//     Converte as coordenadas recebidas por
// parâmetro e imprime o resultado na tela.
// **********************************************************************
void ImprimePosicao(float x, float y, float z)
{
    float P1[3], P2[3];

    P1[0] = x;
    P1[1] = y;
    P1[2] = z;
    CalculaPonto(P1, P2);
    cout << "X = " << P2[0] << " Y = " << P2[1] << " Z = " << P2[2] << endl;
}

void DesenhaCubo()
{

    glLineWidth(1);
    glutSolidCube(1);

    glLineWidth(3);
    glColor3f(1, 0, 1);
    glutWireCube(1);
}

// **********************************************************************
//  void DesenhaCenario(bool desenha)
//        se desenha == true
//        então, desenha o cenário
//        senão, imprime as coordenadas do centro do objeto
//
// **********************************************************************
void DesenhaCenario(bool desenha)
{
    glPushMatrix();
    glTranslatef(xA, yA, -1.0f);
    glRotatef(AngA, 0, 0, 1);
    glColor3f(1, 0, 0);
    if (desenha)
        DesenhaCubo();
    else
    {
        cout << "Centro do Cubo Vermelho:  ";
        ImprimePosicao(0, 0, 0);
    }
    glPopMatrix();

    glPushMatrix();
    glTranslatef(xB, yB, -1.0f);
    glRotatef(AngB, 0, 0, 1);
    glColor3f(0, 0, 1);
    if (desenha)
        DesenhaCubo();
    else
    {
        cout << "Centro do Cubo Azul:  ";
        ImprimePosicao(0, 0, 0);
    }
    glPopMatrix();

    glPushMatrix();
    glTranslatef(xC, yC, -1.0f);
    glRotatef(AngC, 0, 0, 1);
    glColor3f(1, 1, 0);
    if (desenha)
        DesenhaCubo();
    else
    {
        cout << "Centro do Cubo Amarelo:  ";
        ImprimePosicao(0, 0, 0);

        cout << "\n";
    }
    glPopMatrix();
}

// **********************************************************************
//  void display( void )
//
// **********************************************************************
void display(void)
{

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (fazCalculoPonto)
    {
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        DesenhaCenario(false);
        glPopMatrix();
        fazCalculoPonto = false;
    }

    PosicUser();
    DesenhaCenario(true);

    glutSwapBuffers();
}

// **********************************************************************
//  void keyboard ( unsigned char key, int x, int y )
//
//
// **********************************************************************
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27:     // Termina o programa qdo
        exit(0); // a tecla ESC for pressionada
        break;
    case ' ':
        fazCalculoPonto = true;
        break;
    // As teclas C, V, B rotacionam, respectivamente, os cubos vermelho, azul e amarelo
    case 'c':
    case 'C':
        AngA += 5;
        break;
    case 'v':
    case 'V':
        AngB += 5;
        break;
    case 'b':
    case 'B':
        AngC += 5;
        break;

        // O primeiro if de cada caso verifica se o cubo não ficará dentro de outro, enquanto o segundo if verifica se o cubo não sairá do limite da telaw
        // As teclas WASD movimentam o cubo vermelho
    case 'a':
    case 'A':
        if ((xA - 1 != xB || yA != yB) && (xA - 1 != xC || yA != yC))
        {
            if (xA >= -5)
            {
                xA -= 1;
            }
        }
        break;
    case 'd':
    case 'D':
        if ((xA + 1 != xB || yA != yB) && (xA + 1 != xC || yA != yC))
        {
            if (xA <= 5)
            {
                xA += 1;
            }
        }
        break;
    case 'w':
    case 'W':
        if ((yA + 1 != yB || xA != xB) && (yA + 1 != yC || xA != xC))
        {
            if (yA <= 2)
            {
                yA += 1;
            }
        }
        break;
    case 's':
    case 'S':
        if ((yA - 1 != yB || xA != xB) && (yA - 1 != yC || xA != xC))
        {
            if (yA >= -2)
            {
                yA -= 1;
            }
        }
        break;

        // As teclas TFGH movimentam o cubo azul
    case 'f':
    case 'F':
        if ((xB - 1 != xA || yB != yA) && (xB - 1 != xC || yB != yC))
        {
            if (xB >= -5)
            {
                xB -= 1;
            }
        }
        break;
    case 'h':
    case 'H':
        if ((xB + 1 != xA || yB != yA) && (xB + 1 != xC || yB != yC))
        {
            if (xB <= 5)
            {
                xB += 1;
            }
        }
        break;
    case 'T':
    case 't':
        if ((yB + 1 != yA || xB != xA) && (yB + 1 != yC || xB != xC))
        {
            if (yB <= 2)
            {
                yB += 1;
            }
        }
        break;
    case 'g':
    case 'G':
        if ((yB - 1 != yA || xB != xA) && (yB - 1 != yC || xB != xC))
        {
            if (yB >= -2)
            {
                yB -= 1;
            }
        }
        break;

        // As teclas IJKL movimentam o cubo amarelo
    case 'j':
    case 'J':
        if ((xC - 1 != xA || yC != yA) && (xC - 1 != xB || yC != yB))
        {
            if (xC >= -5)
            {
                xC -= 1;
            }
        }
        break;
    case 'l':
    case 'L':
        if ((xC + 1 != xA || yC != yA) && (xC + 1 != xB || yC != yB))
        {
            if (xC <= 5)
            {
                xC += 1;
            }
        }
        break;
    case 'i':
    case 'I':
        if ((yC + 1 != yA || xC != xA) && (yC + 1 != yB || xC != xB))
        {
            if (yC <= 2)
            {
                yC += 1;
            }
        }
        break;
    case 'k':
    case 'K':
        if ((yC - 1 != yA || xC != xA) && (yC - 1 != yB || xC != xB))
        {
            if (yC >= -2)
            {
                yC -= 1;
            }
        }
        break;

    default:
        break;
    }
}

// **********************************************************************
//  void arrow_keys ( int a_keys, int x, int y )
//
//
// **********************************************************************
void arrow_keys(int a_keys, int x, int y)
{
    switch (a_keys)
    {
    case GLUT_KEY_UP:     // When Up Arrow Is Pressed...
        glutFullScreen(); // Go Into Full Screen Mode
        break;
    case GLUT_KEY_DOWN: // When Down Arrow Is Pressed...
        glutReshapeWindow(935, 500);
        break;
    default:
        break;
    }
}

// **********************************************************************
//  void main ( int argc, char** argv )
//
//
// **********************************************************************
int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_DEPTH | GLUT_RGB); // | GLUT_STEREO);// | GLUT_DOUBLE | GLUT_RGBA );
    // glutInitDisplayMode (GLUT_RGB | GLUT_DEPTH | GLUT_STEREO);// | GLUT_DOUBLE | GLUT_RGBA );

    glutInitWindowPosition(0, 0);
    glutInitWindowSize(935, 500);
    glutCreateWindow("Computação Gráfica - Transformações Hierárquicas 3D");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(arrow_keys);
    glutIdleFunc(display);

    glutMainLoop();
    return 0;
}
