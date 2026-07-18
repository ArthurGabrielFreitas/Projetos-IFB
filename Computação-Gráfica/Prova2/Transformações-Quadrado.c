#include <GL/glut.h>
#include <math.h>

float rotationAngle = 0.0;
float scaleFactor = 0;
int transformationFlag = 1;
int aux = 0;

void draw()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glPushMatrix();

    // Aplica as transformações no quadrado apenas após
    // a tecla R ser pressionada pela primeira vez
    if (aux != 0)
    {
        glTranslatef(4.0, 4.0, 0.0);
        glRotatef(rotationAngle, 0.0, 0.0, 1.0);
        glScalef(scaleFactor, scaleFactor, 1.0);
        glTranslatef(-4.0, -4.0, 0.0);
    }

    glBegin(GL_QUADS);
    glColor3f(1.0, 0.212, 0.212);
    glVertex2f(4.0, 5.0);
    glVertex2f(3.0, 4.0);
    glVertex2f(4.0, 3.0);
    glVertex2f(5.0, 4.0);
    glEnd();

    glPopMatrix();

    glFlush();
}

void keyboard(unsigned char key, int x, int y)
{
    if (key == 'r')
    {
        if (transformationFlag == 1)
        {
            // Configura os parâmentros para o quadrado transformado
            transformationFlag--;
            rotationAngle = 45.0;
            scaleFactor = sqrt(2.0);
        }
        else
        {
            // Configura os parâmentros padrão do quadrado
            transformationFlag++;
            rotationAngle = 0.0;
            scaleFactor = 1;
        }
        aux = 1;
        glutPostRedisplay();
    }
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Transformações");

    glutDisplayFunc(draw);
    glutKeyboardFunc(keyboard);

    glClearColor(0, 0, 0, 0.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 6, 0, 6, -1.0, 1.0);

    glutMainLoop();

    return 0;
}
