#include <GL/glut.h>
int atualiza = 0;

void draw()
{
    glClear(GL_COLOR_BUFFER_BIT);
    // Rotaciona todos os desenhos em 90 graus no sentido anti-horário e diminui a escala pela metade
    if (atualiza == 1)
    {
        glTranslatef(0.0, 17.0, 0.0);   // Move o ponto de rotação para a ponta superior do triângulo
        glRotatef(90.0, 0.0, 0.0, 1.0); // Aplica a rotação
        glTranslatef(10.0, -13.0, 0.0);
        glTranslatef(0.0, -17.0, 0.0); // Move de volta para a posição original
        glScalef(0.5, 0.5, 1.0);
    }

    glPushMatrix();

    glBegin(GL_TRIANGLES);
    glColor3f(1.0, 0.0, 0.0);
    glVertex2f(0.0, 17.0); // Primeiro vértice (ponta superior)
    glColor3f(0.0, 1.0, 0.0);
    glVertex2f(17.0, 5); // Segundo vértice (ponta direita inferior)
    glColor3f(0.0, 0.0, 1.0);
    glVertex2f(-17.0, 5); // Terceiro vértice (ponta esquerda inferior)
    glEnd();

    // Desenho do quadrado
    glBegin(GL_QUADS);
    glColor3f(0.0, 0.0, 1.0);
    glVertex2f(-17.0, 5);     // Canto superior esquerdo do quadrado
    glVertex2f(17.0, 5);      // Canto superior direito do quadrado
    glVertex2f(17.0, -17.0);  // Canto inferior direito do quadrado
    glVertex2f(-17.0, -17.0); // Canto inferior esquerdo do quadrado
    glEnd();

    // Desenho do retângulo no centro do quadrado
    glBegin(GL_QUADS);
    glColor3f(1.0, 1.0, 1.0); // Cor branca
    glVertex2f(-4.0, 0.0);    // Canto superior esquerdo do retângulo
    glVertex2f(4.0, 0.0);     // Canto superior direito do retângulo
    glVertex2f(4.0, -17.0);   // Canto inferior direito do retângulo
    glVertex2f(-4.0, -17.0);  // Canto inferior esquerdo do retângulo
    glEnd();

    // Desenho dos quatro quadrados na região direita superior
    glColor3f(1.0, 1.0, 1.0); // Cor verde

    // Primeiro quadrado
    glBegin(GL_QUADS);
    glVertex2f(5.0, 0.0);  // Canto superior esquerdo
    glVertex2f(8.5, 0.0);  // Canto superior direito
    glVertex2f(8.5, -3.5); // Canto inferior direito
    glVertex2f(5.0, -3.5); // Canto inferior esquerdo
    glEnd();

    // Segundo quadrado
    glBegin(GL_QUADS);
    glVertex2f(9.5, 0.0);   // Canto superior esquerdo
    glVertex2f(13.0, 0.0);  // Canto superior direito
    glVertex2f(13.0, -3.5); // Canto inferior direito
    glVertex2f(9.5, -3.5);  // Canto inferior esquerdo
    glEnd();

    // Terceiro quadrado
    glBegin(GL_QUADS);
    glVertex2f(5.0, -4.5); // Canto superior esquerdo
    glVertex2f(8.5, -4.5); // Canto superior direito
    glVertex2f(8.5, -8.0); // Canto inferior direito
    glVertex2f(5.0, -8.0); // Canto inferior esquerdo
    glEnd();

    // Quarto quadrado
    glBegin(GL_QUADS);
    glVertex2f(9.5, -4.5);  // Canto superior esquerdo
    glVertex2f(13.0, -4.5); // Canto superior direito
    glVertex2f(13.0, -8.0); // Canto inferior direito
    glVertex2f(9.5, -8.0);  // Canto inferior esquerdo
    glEnd();

    glPopMatrix();

    glFlush();
}

// Função de teclado para capturar entrada do usuário
void keyboard(unsigned char key, int x, int y)
{
    if (atualiza == 0)
    {
        if (key == 'r' || key == 'R')
        {
            atualiza = 1;

            // Solicita uma nova renderização da cena
            glutPostRedisplay();
        }
    }
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 800); // Aumentei o tamanho da janela
    glutCreateWindow("Exemplo de OpenGL");

    // Registra a função de desenho
    glutDisplayFunc(draw);

    glClearColor(0.0, 0.0, 0.0, 0.0);

    // Aperte 'r' para aplicar as modificações
    glutKeyboardFunc(keyboard);

    // Define a matriz de projeção para criar o sistema de coordenadas desejado
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-45, 45, -45, 45, -1.0, 1.0); // Ajustei os limites

    glutMainLoop();

    return 0;
}