#include <GL/glut.h>
#include <stdlib.h>

// protótipos das funções
void init(void);
void display(void);
void keyboard(unsigned char key, int x, int y);

// função principal
int main(int argc, char **argv)
{
    glutInit(&argc, argv);                       // inicializa o glut
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); // especifica o uso de cores e buffers
    glutInitWindowSize(256, 256);                // especifica as dimensões da janela
    glutInitWindowPosition(100, 100);            // especifica onde a janela aparece na tela
    glutCreateWindow("Desenhando uma linha");    // cria a janela
    init();
    glutDisplayFunc(display);   // função que será redesenhada pelo GLUT
    glutKeyboardFunc(keyboard); // funções de teclado
    glutMainLoop();             // mostra todas as janelas criadas
    return 0;
}

// definição de cada função

void init(void)
{
    glClearColor(0.0, 0.0, 0.0, 1.0); // cor de fundo
    glOrtho(0, 256, 0, 256, -1, 1);   // modo de projeção ortogonal
}

void display(void)
{

    glClear(GL_COLOR_BUFFER_BIT); // limpa a janela
    glColor3f(1.0, 1.0, 1.0);     // cor da linha
    glLineWidth(4.0);
    glBegin(GL_LINES);
    glVertex2i(40, 200);
    glVertex2i(200, 10); // coordenadas inicial e final da linha
    glEnd();
    glFlush();
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27: // tecla Esc (encerra o programa)
        exit(0);
        break;
    }
}
