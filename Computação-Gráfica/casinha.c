#include <GL/freeglut.h>

void drawHouse() {
    glTranslatef(0.0, -0.15, 0.0);
    glScalef(0.5, 0.5, 1.0); // Reduz a escala pela metade em x e y


    // Fundação Quadrada (aumentada)
    glColor3f(0.3568627451, 0.5725490196, 0.8980392157); // Cor azul
    glBegin(GL_QUADS);
    glVertex2f(-0.4, -0.4); // Canto inferior esquerdo
    glVertex2f(0.4, -0.4);  // Canto inferior direito
    glVertex2f(0.4, 0.4);   // Canto superior direito
    glVertex2f(-0.4, 0.4);  // Canto superior esquerdo
    glEnd();

    // Teto Triangular
    glColor3f(0.8117647059, 0.3529411765, 0.3529411765); // Cor vermelha
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.5, 0.4); // Canto superior esquerdo
    glVertex2f(0.5, 0.4);  // Canto superior direito
    glVertex2f(0.0, 0.7);  // Topo
    glEnd();

    // Porta Retangular
    glColor3f(1.0, 1.0, 1.0); // Cor branca
    glPushMatrix();
    glTranslatef(-0.15, 0.0, 0.0);
    glBegin(GL_QUADS);
    glVertex2f(-0.1, -0.4); // Canto inferior esquerdo
    glVertex2f(0.1, -0.4);  // Canto inferior direito
    glVertex2f(0.1, 0.0);   // Canto superior direito
    glVertex2f(-0.1, 0.0);  // Canto superior esquerdo
    glEnd();
    glPopMatrix();

    // Janelas (quatro janelas menores)
    // glColor3f(0.5, 0.5, 0.5); // Cor cinza
    float windowSize = 0.08;   // Tamanho das janelas

    for (float y = 0.05; y < 0.25; y += 0.15) {
        for (float x = 0.1; x < 0.4; x += 0.15) {
            glBegin(GL_QUADS);
            glVertex2f(x, y);             // Canto inferior esquerdo
            glVertex2f(x + windowSize, y); // Canto inferior direito
            glVertex2f(x + windowSize, y + windowSize); // Canto superior direito
            glVertex2f(x, y + windowSize); // Canto superior esquerdo
            glEnd();
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawHouse();
    glFlush();
}

void reshape(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-0.6, 0.6, -0.6, 0.6, -1.0, 1.0); // Altere o tamanho da janela de exibição
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600); // Altere o tamanho da janela inicial
    glutCreateWindow("Casa OpenGL");
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
