#include <GL/freeglut.h>

// Rotation angle
float angle = 0.0f;

// Initialization
void init() {
    glEnable(GL_DEPTH_TEST);      // Enable depth testing
    glClearColor(0.0, 0.0, 0.0, 1.0); // Black background
}

// Handle window resize & projection
void reshape(int w, int h) {
    if (h == 0) h = 1;

    float ratio = (float)w / (float)h;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, ratio, 1.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

// Display function
void display() {

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Move cube backward
    glTranslatef(0.0f, 0.0f, -6.0f);

    // Rotate cube
    glRotatef(angle, 1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);

    // FRONT (Red)
    glColor3f(1,0,0);
    glVertex3f(-1,-1, 1);
    glVertex3f( 1,-1, 1);
    glVertex3f( 1, 1, 1);
    glVertex3f(-1, 1, 1);

    // BACK (Green)
    glColor3f(0,1,0);
    glVertex3f(-1,-1,-1);
    glVertex3f(-1, 1,-1);
    glVertex3f( 1, 1,-1);
    glVertex3f( 1,-1,-1);

    // LEFT (Blue)
    glColor3f(0,0,1);
    glVertex3f(-1,-1,-1);
    glVertex3f(-1,-1, 1);
    glVertex3f(-1, 1, 1);
    glVertex3f(-1, 1,-1);

    // RIGHT (Yellow)
    glColor3f(1,1,0);
    glVertex3f( 1,-1,-1);
    glVertex3f( 1, 1,-1);
    glVertex3f( 1, 1, 1);
    glVertex3f( 1,-1, 1);

    // TOP (Cyan)
    glColor3f(0,1,1);
    glVertex3f(-1, 1,-1);
    glVertex3f(-1, 1, 1);
    glVertex3f( 1, 1, 1);
    glVertex3f( 1, 1,-1);

    // BOTTOM (Magenta)
    glColor3f(1,0,1);
    glVertex3f(-1,-1,-1);
    glVertex3f( 1,-1,-1);
    glVertex3f( 1,-1, 1);
    glVertex3f(-1,-1, 1);

    glEnd();

    glutSwapBuffers();
}

// Animation timer
void timer(int value) {
    angle += 1.0f;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

// Main function
int main(int argc, char** argv) {

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Rotating Cube - AR/VR Lab");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}