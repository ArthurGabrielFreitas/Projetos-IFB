// Quadrado.c - Isabel H. Manssour
// Um programa OpenGL simples que desenha um
// quadrado em  uma janela GLUT.
// Este código está baseado no GLRect.c, exemplo
// disponível no livro "OpenGL SuperBible",
// 2nd Edition, de Richard S. e Wright Jr.

#include <GL/glut.h>
#include <stdlib.h>

// Variáveis globais

GLint tx, ty, angulo;
GLfloat ex, ey;

// Função callback chamada para fazer o desenho
void Desenha(void)
{
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        // Limpa a janela de visualização com a cor de fundo especificada
        glClear(GL_COLOR_BUFFER_BIT);

        // glRotatef(270, 0.0f, 0.0f, 1.0f);
        glTranslatef(tx, ty, 0);
        glScalef(ex, ey, 1);
        glRotatef(angulo, 0, 0, 1);

        glLineWidth(3);
        glBegin(GL_TRIANGLES);
        glColor3f(0.9f, 0.0f, 0.6f); // Púrpura
        glVertex2i(-50, 25);
        glColor3f(0.0f, 0.6f, 0.9f); // Ciano
        glVertex2i(0, 75);
        glColor3f(0.9f, 0.0f, 0.6f); // Púrpura
        glVertex2i(50, 25);
        glEnd();
        glBegin(GL_LINE_LOOP);
        glColor3f(0.9f, 0.4f, 0.6f); // Rosa
        glVertex2i(-50, -75);
        glVertex2i(-50, 24);
        glVertex2i(50, 24);
        glVertex2i(50, -75);
        glEnd();

        // Executa os comandos OpenGL
        glFlush();
}

// Inicializa parâmetros de rendering
void Inicializa(void)
{
        // Inicializa variáveis para a função de interação com o teclado
        tx = 0;
        ty = 0;
        angulo = 0;
        ex = 1;
        ey = 1;
        // Define a cor de fundo da janela de visualização como cinza
        glClearColor(0.4f, 0.4f, 0.4f, 1.0f);
}

void TeclasEspeciais(int key, int x, int y)
{
        glTranslatef(tx, ty, 0);

        glScalef(ex, ey, 1);

        glRotatef(angulo, 0, 0, 1);

        switch (key)
        {
                // Rotaciona o objeto para a esquerda 15°
        case GLUT_KEY_PAGE_UP:
                angulo += 15;
                break;

                // Rotaciona o objeto para a direita 15°
        case GLUT_KEY_PAGE_DOWN:
                angulo += -15;
                break;

                // Aumenta o tamanho do objeto em 1 unidade
        case GLUT_KEY_HOME:
                if (ex < 5 && ey < 5)
                {
                        ex += 1;
                        ey += 1;
                }
                break;

                // Diminui o tamanho do objeto em 1 unidade
        case GLUT_KEY_END:
                if (ex > 1 && ey > 1)
                {
                        ex -= 1;
                        ey -= 1;
                }
                break;

                // Move o objeto para cima 10 unidades
        case GLUT_KEY_UP:
                if (ty <= 169)
                {
                        ty += 10;
                }
                break;

                // Move o objeto para baixo 10 unidades
        case GLUT_KEY_DOWN:
                if (ty >= -169)
                {
                        ty -= 10;
                }
                break;

                // Move o objeto para a esquerda 10 unidades
        case GLUT_KEY_LEFT:
                if (tx >= -199)
                {
                        tx -= 10;
                }
                break;

                // Move o objeto para a direita 10 unidades
        case GLUT_KEY_RIGHT:
                if (tx <= 199)
                {
                        tx += 10;
                }
                break;
        }
        glutPostRedisplay();
}

// Função callback chamada quando o tamanho da janela é alterado
void AlteraTamanhoJanela(GLsizei w, GLsizei h)
{
        // Evita a divisao por zero
        if (h == 0)
                h = 1;

        // Especifica as dimensões da Viewport
        glViewport(0, 0, w, h);

        // Inicializa o sistema de coordenadas
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        // Estabelece a janela de seleção (left, right, bottom, top)
        gluOrtho2D(-250.0f, 250.0f, -250.0f, 250.0f);
        // if (w <= h)
        //         gluOrtho2D(0.0f, 250.0f, 0.0f, 250.0f * h / w);
        // else
        //         gluOrtho2D(0.0f, 250.0f * w / h, 0.0f, 250.0f);
}

// Programa Principal
int main(int argc, char **argv)
{
        glutInit(&argc, argv);
        glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
        glutInitWindowSize(400, 350);
        glutInitWindowPosition(10, 10);
        glutCreateWindow("Quadrado");
        glutDisplayFunc(Desenha);
        glutReshapeFunc(AlteraTamanhoJanela);
        glutSpecialFunc(TeclasEspeciais);
        Inicializa();
        glutMainLoop();
}
