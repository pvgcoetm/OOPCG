/* 
Name: Nachiket Bedekar
Roll Number: 5044
CRN: 25113044
Assignment 8 : DDA Line Drawing Algorithm
*/

#include <GL/glut.h>
#include <iostream>
#include <cmath>
using namespace std;

int width = 800, height = 600;
int lineType = 1;
int clickCount = 0;

int x1, y1, x2, y2;

void drawPixel(int x, int y)
{
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void DDA(int x1, int y1, int x2, int y2, int type)
{
    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = max(abs(dx), abs(dy));

    if (steps == 0)
    {
        drawPixel(x1, y1);
        return;
    }

    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    float x = x1;
    float y = y1;

    glColor3f(1.0, 0.0, 0.0);

    for (int i = 0; i <= steps; i++)
    {
        bool draw = false;

        switch (type)
        {
            case 1:
                draw = true;
                break;

            case 2:
                draw = (i % 5 == 0);
                break;

            case 3:
                draw = (i % 15 < 9);
                break;

            case 4:
                draw = true;
                break;
        }

        if (draw)
            drawPixel(round(x), round(y));

        x += xInc;
        y += yInc;
    }
}

void drawAxes()
{
    glColor3f(0.0, 0.0, 0.0);

    glBegin(GL_LINES);

    glVertex2i(-width / 2, 0);
    glVertex2i(width / 2, 0);

    glVertex2i(0, -height / 2);
    glVertex2i(0, height / 2);

    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawAxes();

    if (clickCount == 2)
    {
        if (lineType == 4)
            glPointSize(3.0);
        else
            glPointSize(1.0);

        DDA(x1, y1, x2, y2, lineType);
    }

    glFlush();
}

void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        int mx = x - width / 2;
        int my = height / 2 - y;

        if (clickCount == 0 || clickCount == 2)
        {
            x1 = mx;
            y1 = my;
            clickCount = 1;

            cout << "Starting Point: ("
                 << x1 << ", " << y1 << ")" << endl;
        }
        else
        {
            x2 = mx;
            y2 = my;
            clickCount = 2;

            cout << "Ending Point: ("
                 << x2 << ", " << y2 << ")" << endl;
        }

        glutPostRedisplay();
    }
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case '1':
            lineType = 1;
            cout << "Simple Line Selected" << endl;
            break;

        case '2':
            lineType = 2;
            cout << "Dotted Line Selected" << endl;
            break;

        case '3':
            lineType = 3;
            cout << "Dashed Line Selected" << endl;
            break;

        case '4':
            lineType = 4;
            cout << "Solid Line Selected" << endl;
            break;

        case 'c':
        case 'C':
            clickCount = 0;
            cout << "Screen Cleared" << endl;
            break;

        case 27:
            exit(0);
    }

    glutPostRedisplay();
}

void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-width / 2, width / 2,
               -height / 2, height / 2);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(width, height);

    glutCreateWindow("DDA Line Drawing Algorithm");

    init();

    cout << "DDA LINE DRAWING ALGORITHM" << endl;
    cout << "1. Simple Line" << endl;
    cout << "2. Dotted Line" << endl;
    cout << "3. Dashed Line" << endl;
    cout << "4. Solid Line" << endl;
    cout << "C. Clear Screen" << endl;
    cout << "ESC. Exit" << endl;

    cout << "\nSelect line type using keyboard." << endl;
    cout << "Click two points using mouse." << endl;

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}