/*
Name: Nachiket Bedekar
Roll Number: 5044
CRN: 25113044
Assignment 10: Bresenham Circle Drawing Algorithm
*/

#include <GL/glut.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

int W = 800, H = 600;
bool waitingForRadius = false;
bool objectMode = false;

struct Point {
    int x, y;
};

struct Circle {
    Point center;
    int radius;
    bool isObject;
};

vector<Circle> circles;
Point firstPoint;

// Plot pixel using Cartesian coordinates
void plotPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x + W / 2, H / 2 - y);
    glEnd();
}

// Plot eight symmetric points
void plot8Points(int xc, int yc, int x, int y) {
    plotPixel(xc + x, yc + y);
    plotPixel(xc - x, yc + y);
    plotPixel(xc + x, yc - y);
    plotPixel(xc - x, yc - y);

    plotPixel(xc + y, yc + x);
    plotPixel(xc - y, yc + x);
    plotPixel(xc + y, yc - x);
    plotPixel(xc - y, yc - x);
}

// Bresenham Circle Drawing Algorithm
void bresenhamCircle(int xc, int yc, int r) {
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    while (x <= y) {
        plot8Points(xc, yc, x, y);

        if (d < 0) {
            d = d + 4 * x + 6;
        }
        else {
            d = d + 4 * (x - y) + 10;
            y--;
        }

        x++;
    }
}

// Draw flower using circles
void drawFlower(int xc, int yc, int r) {
    int petalRadius = r / 2;

    glColor3f(1.0f, 0.0f, 0.0f);

    bresenhamCircle(xc, yc, petalRadius);

    glColor3f(0.8f, 0.0f, 0.8f);

    bresenhamCircle(xc + r, yc, petalRadius);
    bresenhamCircle(xc - r, yc, petalRadius);
    bresenhamCircle(xc, yc + r, petalRadius);
    bresenhamCircle(xc, yc - r, petalRadius);

    bresenhamCircle(xc + r / 2, yc + r / 2, petalRadius);
    bresenhamCircle(xc - r / 2, yc + r / 2, petalRadius);
    bresenhamCircle(xc + r / 2, yc - r / 2, petalRadius);
    bresenhamCircle(xc - r / 2, yc - r / 2, petalRadius);
}

// Display text
void drawText(int x, int y, const char* text) {
    glRasterPos2i(x, y);

    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *text);
        text++;
    }
}

// Draw coordinate axes
void drawAxes() {
    glColor3f(0.6f, 0.6f, 0.6f);

    glBegin(GL_LINES);

    glVertex2i(0, H / 2);
    glVertex2i(W, H / 2);

    glVertex2i(W / 2, 0);
    glVertex2i(W / 2, H);

    glEnd();

    glColor3f(0.0f, 0.0f, 1.0f);

    drawText(W / 2 + 10, H / 2 - 10, "(0,0)");

    drawText(3 * W / 4, H / 4, "I");
    drawText(W / 4, H / 4, "II");
    drawText(W / 4, 3 * H / 4, "III");
    drawText(3 * W / 4, 3 * H / 4, "IV");
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawAxes();

    glPointSize(2.0f);

    for (const auto &c : circles) {
        if (c.isObject) {
            drawFlower(c.center.x, c.center.y, c.radius);
        }
        else {
            glColor3f(1.0f, 0.0f, 0.0f);

            bresenhamCircle(
                c.center.x,
                c.center.y,
                c.radius
            );
        }
    }

    glFlush();
}

// Mouse function
void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON ||
        state != GLUT_DOWN)
        return;

    Point p;
    p.x = x - W / 2;
    p.y = H / 2 - y;

    if (!waitingForRadius) {
        firstPoint = p;
        waitingForRadius = true;

        cout << "Center: ("
             << p.x << ", " << p.y << ")" << endl;
    }
    else {
        int dx = p.x - firstPoint.x;
        int dy = p.y - firstPoint.y;

        int radius = round(sqrt(dx * dx + dy * dy));

        circles.push_back({
            firstPoint,
            radius,
            objectMode
        });

        waitingForRadius = false;

        cout << "Radius: " << radius << endl;
    }

    glutPostRedisplay();
}

// Keyboard function
void keyboard(unsigned char key, int x, int y) {
    if (key == '1') {
        objectMode = false;
        waitingForRadius = false;

        cout << "Circle Mode Selected" << endl;
    }

    if (key == '2') {
        objectMode = true;
        waitingForRadius = false;

        cout << "Flower Object Mode Selected" << endl;
    }

    if (key == 'c' || key == 'C') {
        circles.clear();
        waitingForRadius = false;

        cout << "Screen Cleared" << endl;
    }

    if (key == 'q' || key == 'Q' || key == 27) {
        exit(0);
    }

    glutPostRedisplay();
}

// Resize function
void reshape(int w, int h) {
    W = w;
    H = h;

    glViewport(0, 0, W, H);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, W, H, 0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main function
int main(int argc, char **argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(W, H);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Bresenham Circle Drawing Algorithm");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);

    cout << "\nBRESENHAM CIRCLE DRAWING ALGORITHM\n";
    cout << "---------------------------------\n";
    cout << "1 - Draw Circle\n";
    cout << "2 - Draw Flower Object\n";
    cout << "C - Clear Screen\n";
    cout << "Q - Quit\n";
    cout << "ESC - Exit\n";
    cout << "---------------------------------\n";
    cout << "First Click  - Select Center\n";
    cout << "Second Click - Select Radius\n";

    glutMainLoop();

    return 0;
}

