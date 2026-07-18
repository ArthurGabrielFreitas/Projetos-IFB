#include <GL/glut.h> // GLUT, includes glu.h and gl.h

int refreshMillis = 60; // Refresh period in milliseconds

int max = 1;
int min = 0;

GLfloat xSpeed = 0.02f;
GLfloat xWheel = 0.5f;

void draw_wheel()
{
    int iTimeElapsed = glutGet(GLUT_ELAPSED_TIME);
    float fRevolveScale1 = 0.2f;
    float fRevolveScale2 = 0.4f;
    long i;

    // clear all pixels
    glClear(GL_COLOR_BUFFER_BIT);

    // push temp state
    glPushMatrix();

    // translate to center
    
    glTranslatef(xWheel, 0.5f, 0.0);

    // rotate around pivot
    glRotatef(iTimeElapsed * fRevolveScale1, 0.0, 0.0, 1.0);

    glColor3f(0.129412f, 0.129412f, 0.129412f);
    glutSolidSphere(0.1f, 16, 16);

    // five bolts, step 72 degree (72*5=360 degree)
    glColor3f(1.0, 1.0, 1.0);
    for (i = 0; i < 5; ++i)
    {
        glPushMatrix();
        glRotatef(72.0f * i, 0.0, 0.0, 1.0); // rotate coordinate 72 degree
        glTranslatef(0.04f, 0.0, 0.0);       // translate on the rotated coordinate
        glutSolidSphere(0.01f, 16, 16);
        glPopMatrix();
    }

    glTranslatef(0.0f, 0.0f, 0.0f); // translate on the rotated coordinate
    glutSolidSphere(0.01, 16, 16);

    // pop temp state
    glPopMatrix();

    glFlush();

    xWheel += xSpeed;

    if (xWheel > max)
    {
        xWheel = max;
        xSpeed = -xSpeed;
    }
    else if (xWheel < min)
    {
        xWheel = min;
        xSpeed = -xSpeed;
    }
}

void Temporizador(int value)
{
    glutPostRedisplay();                           // Post a paint request to activate display()
    glutTimerFunc(refreshMillis, Temporizador, 0); // subsequent timer call at milliseconds
}

int main(int argc, char **argv)

{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(400, 400);
    glutInitWindowPosition(10, 10);
    glutCreateWindow("(-Roda em Movimento-)");
    /* select clearing (background) color */
    glClearColor(1.0, 1.0, 1.0, 1.0);
    /* initialize viewing values */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glutDisplayFunc(draw_wheel);
    glutTimerFunc(0, Temporizador, 0); // First timer call immediately
    glutMainLoop();
    return 0;
}