#include <GL/glut.h>

void draw()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_TRIANGLES);         // Desenha triângulo
    glColor3f(0.275, 0.82, 0.216); // Seleciona a cor verde
    glVertex2f(10.0, 10.0);
    glVertex2f(20.0, 50.0);
    glVertex2f(30.0, 10.0);
    glEnd();

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Triângulo verde com fundo azul");

    glutDisplayFunc(draw);

    glClearColor(0.129, 0.294, 0.631, 0.0); // Define a cor azul para o fundo

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-50, 50, -50, 50, -1.0, 1.0); // Define as coordenadas do plano

    glutMainLoop();

    return 0;
}