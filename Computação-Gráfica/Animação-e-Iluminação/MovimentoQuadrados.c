#include <GL/glut.h> // GLUT, includes glu.h and gl.h

int refreshMillis = 60; // Refresh period in milliseconds

GLfloat angle = 0.0f; // Current rotational angle of the shapes

GLfloat xMax, xMin, yMax, yMin;

GLfloat xAspeed = 0.02f;
GLfloat yAspeed = 0.02f;
GLfloat xBspeed = 0.04f;
GLfloat yBspeed = 0.04f;
GLfloat xSqA = 0.15f;
GLfloat ySqA = 0;

GLfloat xSqB = -0.15f;
GLfloat ySqB = 0;

// Projection clipping area
GLdouble clipAreaXLeft, clipAreaXRight, clipAreaYBottom, clipAreaYTop;

void initGL()
{
    // Set "clearing" or background color
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black and opaque
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer
    glMatrixMode(GL_MODELVIEW);   // To operate on Model-View matrix
    glLoadIdentity();             // Reset the model-view matrix

    glPushMatrix();                     // Save model-view matrix setting
    glTranslatef(xSqA, ySqA, 0.0f);     // Translate
    glRotatef(angle, 0.0f, 0.0f, 1.0f); // rotate by angle in degrees
    // glTranslatef(-0.5f, 0.4f, 0.0f);    // Translate
    glBegin(GL_QUADS);           // Each set of 4 vertices form a quad
    glColor3f(1.0f, 0.0f, 0.0f); // Red
    glVertex2f(-0.12f, 0.12f);
    glVertex2f(0.12f, 0.12f);
    glVertex2f(0.12f, -0.12f);
    glVertex2f(-0.12f, -0.12f);
    glEnd();
    glPopMatrix(); // Restore the model-view matrix

    glPushMatrix();                 // Save model-view matrix setting
    glTranslatef(xSqB, ySqB, 0.0f); // Translate
    // glTranslatef(-0.4f, -0.3f, 0.0f);   // Translate
    glRotatef(angle, 0.0f, 0.0f, 1.0f); // rotate by angle in degrees
    glBegin(GL_QUADS);
    glColor3f(0.0f, 1.0f, 0.0f); // Green
    glVertex2f(-0.12f, 0.12f);
    glVertex2f(0.12f, 0.12f);
    glVertex2f(0.12f, -0.12f);
    glVertex2f(-0.12f, -0.12f);
    glEnd();
    glPopMatrix(); // Restore the model-view matrix

    if (xSqA > xMax)
    {
        xSqA = xMax;
        xAspeed = -xAspeed;
    }
    else if (xSqA < xMin)
    {
        xSqA = xMin;
        xAspeed = -xAspeed;
    }
    if (ySqA > yMax)
    {
        ySqA = yMax;
        yAspeed = -yAspeed;
    }
    else if (ySqA < yMin)
    {
        ySqA = yMin;
        yAspeed = -yAspeed;
    }

    if (xSqB > xMax)
    {
        xSqB = xMax;
        xBspeed = -xBspeed;
    }
    else if (xSqB < xMin)
    {
        xSqB = xMin;
        xBspeed = -xBspeed;
    }
    if (ySqB > yMax)
    {
        ySqB = yMax;
        yBspeed = -yBspeed;
    }
    else if (ySqB < yMin)
    {
        ySqB = yMin;
        yBspeed = -yBspeed;
    }

    glutSwapBuffers(); // Double buffered - swap the front and back buffers

    // Change the rotational angle after each display()
    angle += 2.0f;
    xSqA += xAspeed;
    ySqA += yAspeed;

    xSqB += xBspeed;
    ySqB += yBspeed;
}

void Temporizador(int value)
{
    glutPostRedisplay();                           // Post a paint request to activate display()
    glutTimerFunc(refreshMillis, Temporizador, 0); // subsequent timer call at milliseconds
}

/* Call back when the windows is re-sized */
void reshape(GLsizei width, GLsizei height)
{
    // Compute aspect ratio of the new window
    if (height == 0)
        height = 1; // To prevent divide by 0
    GLfloat aspect = (GLfloat)width / (GLfloat)height;

    // Set the viewport to cover the new window
    glViewport(0, 0, width, height);

    // Set the aspect ratio of the clipping area to match the viewport
    glMatrixMode(GL_PROJECTION); // To operate on the Projection matrix
    glLoadIdentity();            // Reset the projection matrix
    if (width >= height)
    {
        clipAreaXLeft = -1.0 * aspect;
        clipAreaXRight = 1.0 * aspect;
        clipAreaYBottom = -1.0;
        clipAreaYTop = 1.0;
    }
    else
    {
        clipAreaXLeft = -1.0;
        clipAreaXRight = 1.0;
        clipAreaYBottom = -1.0 / aspect;
        clipAreaYTop = 1.0 / aspect;
    }
    gluOrtho2D(clipAreaXLeft, clipAreaXRight, clipAreaYBottom, clipAreaYTop);
    xMin = clipAreaXLeft + 0.12f;
    xMax = clipAreaXRight - 0.12f;
    yMin = clipAreaXLeft + 0.12f;
    yMax = clipAreaXRight - 0.12f;
}

/* Main function: GLUT runs as a console application starting at main() */
int main(int argc, char **argv)
{
    glutInit(&argc, argv);                           // Initialize GLUT
    glutInitDisplayMode(GLUT_DOUBLE);                // Enable double buffered mode
    glutInitWindowSize(400, 400);                    // Set the window's initial width & height - non-square
    glutInitWindowPosition(50, 50);                  // Position the window's initial top-left corner
    glutCreateWindow("Animation via Idle Function"); // Create window with the given title
    glutDisplayFunc(display);                        // Register callback handler for window re-paint event
    glutReshapeFunc(reshape);                        // Register callback handler for window re-size event
    glutTimerFunc(0, Temporizador, 0);               // First timer call immediately
    initGL();                                        // Our own OpenGL initialization
    glutMainLoop();                                  // Enter the infinite event-processing loop
    return 0;
}
