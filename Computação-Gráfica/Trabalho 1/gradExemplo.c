#include <GL/glut.h>

void drawGradientSquare() {
    glBegin(GL_QUADS);

    // Define as duas cores do gradiente
    glColor3f(1.0, 0.0, 0.0); // Vermelho
    glVertex2f(-0.5, -0.5);

    glColor3f(0.0, 0.0, 1.0); // Azul
    glVertex2f(0.5, -0.5);

    glColor3f(0.0, 1.0, 0.0); // Verde
    glVertex2f(0.5, 0.5);

    glColor3f(1.0, 1.0, 0.0); // Amarelo
    glVertex2f(-0.5, 0.5);

    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawGradientSquare();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutCreateWindow("Gradient Example");
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glClearColor(0.0, 0.0, 0.0, 1.0);

    glutMainLoop();

    return 0;
}
