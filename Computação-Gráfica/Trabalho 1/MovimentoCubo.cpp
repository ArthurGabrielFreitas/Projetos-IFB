// **********************************************************************
//  MovimentoCubo.cpp
//  	Programa de transformações em um cubo 3D
//
// **********************************************************************

#include <GL/glut.h>
#include <iostream>

using namespace std;
GLfloat ratio;

GLfloat x;
GLfloat y;
GLfloat z;
GLfloat ang;
GLfloat escala;
bool transladar;
bool rotacionar;
bool redimensionar;
bool espelhar;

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
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    Obs[0] = 0;
    Obs[1] = 0;
    Obs[2] = 3;
    Alvo[0] = 0;
    Alvo[1] = 0;
    Alvo[2] = -1;
    AnguloDeVisao = 90;

    x = 0;
    y = 0;
    z = 1;
    ang = 0;
    escala = 1;

    transladar = true;
    rotacionar = false;
    redimensionar = false;
    espelhar = false;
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
    //  Set the viewport to be the entire window
    glViewport(0, 0, w, h);
    // Reset the coordinate system before modifying
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0); // Ajuste conforme necessário
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);

    PosicUser();
}

// **********************************************************************
//  void DesenhaCubo()
//	Desenha as faces do cubo utilizando vértices
//
// **********************************************************************
void DesenhaCubo()
{
    glBegin(GL_QUADS);
    // Face frontal (azul claro)
    glColor3f(0.4, 0.6, 1.0);
    glVertex3f(-0.5, -0.5, -0.5);
    glVertex3f(0.5, -0.5, -0.5);
    glVertex3f(0.5, 0.5, -0.5);
    glVertex3f(-0.5, 0.5, -0.5);

    // Face traseira (azul escuro)
    glColor3f(0.0, 0.2, 0.4);
    glVertex3f(-0.5, -0.5, 0.5);
    glVertex3f(0.5, -0.5, 0.5);
    glVertex3f(0.5, 0.5, 0.5);
    glVertex3f(-0.5, 0.5, 0.5);

    // Face esquerda (verde escuro)
    glColor3f(0.0, 0.4, 0.2);
    glVertex3f(-0.5, -0.5, -0.5);
    glVertex3f(-0.5, -0.5, 0.5);
    glVertex3f(-0.5, 0.5, 0.5);
    glVertex3f(-0.5, 0.5, -0.5);

    // Face direita (verde claro)
    glColor3f(0.4, 0.8, 0.6);
    glVertex3f(0.5, -0.5, -0.5);
    glVertex3f(0.5, 0.5, -0.5);
    glVertex3f(0.5, 0.5, 0.5);
    glVertex3f(0.5, -0.5, 0.5);

    // Face superior (amarelo claro)
    glColor3f(1.0, 0.8, 0.4);
    glVertex3f(-0.5, 0.5, -0.5);
    glVertex3f(-0.5, 0.5, 0.5);
    glVertex3f(0.5, 0.5, 0.5);
    glVertex3f(0.5, 0.5, -0.5);

    // Face inferior (amarelo escuro)
    glColor3f(0.6, 0.4, 0.0);
    glVertex3f(-0.5, -0.5, -0.5);
    glVertex3f(0.5, -0.5, -0.5);
    glVertex3f(0.5, -0.5, 0.5);
    glVertex3f(-0.5, -0.5, 0.5);

    glEnd();
}

// **********************************************************************
//  void DesenhaCenario()
//	Realiza as transformações que serão aplicadas na função DesenhaCubo()
//
// **********************************************************************
void DesenhaCenario()
{
    glPushMatrix();
    glTranslatef(x, y, 0);
    glRotatef(ang, 0, 0, 1);
    glScalef(escala, escala, z);
    DesenhaCubo();
    glPopMatrix();
}

// **********************************************************************
//  void display( void )
//	Responsável por alternar o culling para as faces não serem cortadas
//	após o espelhamento
//
// **********************************************************************
void display(void)
{

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (espelhar)
        glDisable(GL_CULL_FACE);
    else
        glEnable(GL_CULL_FACE);

    PosicUser();
    DesenhaCenario();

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
    case 't':
    case 'T':
        transladar = true;
        rotacionar = false;
        redimensionar = false;
        break;
    case 'r':
    case 'R':
        transladar = false;
        rotacionar = true;
        redimensionar = false;
        break;
    case 's':
    case 'S':
        transladar = false;
        rotacionar = false;
        redimensionar = true;
        break;
    case 'm':
    case 'M':
        z *= -1;
        espelhar = !espelhar;
        break;
    case 'i':
    case 'I':
        init();
    }
}

void arrow_keys(int a_keys, int a, int b)
{
    if (transladar)
    {
        switch (a_keys)
        {
        case GLUT_KEY_LEFT:
            x -= 1;
            break;
        case GLUT_KEY_RIGHT:
            x += 1;
            break;
        case GLUT_KEY_UP:
            y += 1;
            break;
        case GLUT_KEY_DOWN:
            y -= 1;
            break;
        }
    }
    else if (rotacionar)
    {
        switch (a_keys)
        {

        case GLUT_KEY_UP:
            ang += 10;
            break;
        case GLUT_KEY_DOWN:
            ang -= 10;
            break;
        }
    }
    else if (redimensionar)
    {
        switch (a_keys)
        {
        case GLUT_KEY_UP:
            escala += 0.5;
            break;
        case GLUT_KEY_DOWN:
            if (escala > 0.6)
                escala -= 0.5;
            break;
        }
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
    glutCreateWindow("Computação Gráfica - Movimento de cubo");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(arrow_keys);
    glutIdleFunc(display);

    glutMainLoop();
    return 0;
}
