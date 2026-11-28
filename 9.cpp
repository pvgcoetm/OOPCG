/*
Name: Nachiket Bedekar 
Roll Number: 5044
CRN: 25113044
Assignment: DDA Line Drawing Algorithm
*/

#include <GL/glut.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <algorithm>
using namespace std;

int W = 800, H = 600;
int style = 1;
bool objectMode = false;
bool waitingForSecond = false;

struct Point {
    int x, y;
};

struct Line {
    Point a, b;
    int style;
};

vector<Line> lines;
vector<Point> objectPoints;
Point firstPoint;

// Plot pixel using Cartesian coordinates
void plotPixel(int x, int y, float size) {
    glPointSize(size);
    glBegin(GL_POINTS);
    glVertex2i(x + W / 2, H / 2 - y);
    glEnd();
}

// DDA algorithm supporting all slopes
void DDA(int x1, int y1, int x2, int y2, int lineStyle) {
    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = max(abs(dx), abs(dy));

    if (steps == 0) {
        plotPixel(x1, y1, lineStyle == 4 ? 3.0f : 1.0f);
        return;
    }

    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    float x = x1;
    float y = y1;

    for (int i = 0; i <= steps; i++) {
        bool draw = false;

        if (lineStyle == 1)
            draw = true;
        else if (lineStyle == 2)
            draw = (i % 4 == 0);
        else if (lineStyle == 3)
            draw = (i % 12 < 8);
        else if (lineStyle == 4)
            draw = true;

        if (draw) {
            float size = (lineStyle == 4) ? 3.0f : 1.0f;
            plotPixel(round(x), round(y), size);
        }

        x += xInc;
        y += yInc;
    }
}

// Display text
void drawText(int x, int y, const char* text) {
    glRasterPos2i(x, y);

    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *text);
        text++;
    }
}

// Draw axes and quadrant labels
void drawAxes() {
    glColor3f(0.6f, 0.6f, 0.6f);
    glLineWidth(1.0f);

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

    glColor3f(1.0f, 0.0f, 0.0f);

    for (const auto &line : lines) {
        DDA(line.a.x, line.a.y,
            line.b.x, line.b.y,
            line.style);
    }

    glColor3f(0.0f, 0.6f, 0.0f);

    for (const auto &p : objectPoints) {
        plotPixel(p.x, p.y, 6.0f);
    }

    glFlush();
}

// Mouse function
void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
        return;

    Point p;
    p.x = x - W / 2;
    p.y = H / 2 - y;

    if (objectMode) {
        if (!objectPoints.empty()) {
            Point previous = objectPoints.back();
            lines.push_back({previous, p, style});
        }

        objectPoints.push_back(p);

        cout << "Object Point: ("
             << p.x << ", " << p.y << ")" << endl;
    }
    else {
        if (!waitingForSecond) {
            firstPoint = p;
            waitingForSecond = true;

            cout << "Starting Point: ("
                 << p.x << ", " << p.y << ")" << endl;
        }
        else {
            lines.push_back({firstPoint, p, style});
            waitingForSecond = false;

            cout << "Ending Point: ("
                 << p.x << ", " << p.y << ")" << endl;
        }
    }

    glutPostRedisplay();
}

// Keyboard function
void keyboard(unsigned char key, int x, int y) {
    if (key >= '1' && key <= '4') {
        style = key - '0';

        cout << "Selected Line Style: "
             << style << endl;
    }

    if (key == 'o' || key == 'O') {
        objectMode = !objectMode;
        waitingForSecond = false;

        if (objectMode) {
            objectPoints.clear();
        }

        cout << (objectMode
                 ? "Object Mode ON\n"
                 : "Object Mode OFF\n");
    }

    if (key == 'c' || key == 'C') {
        lines.clear();
        objectPoints.clear();
        waitingForSecond = false;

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

    glutCreateWindow("DDA Line Drawing Algorithm");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);

    cout << "\nDDA LINE DRAWING ALGORITHM\n";
    cout << "--------------------------\n";
    cout << "1 - Simple Line\n";
    cout << "2 - Dotted Line\n";
    cout << "3 - Dashed Line\n";
    cout << "4 - Solid Thick Line\n";
    cout << "O - Toggle Object Mode\n";
    cout << "C - Clear Screen\n";
    cout << "Q - Quit\n";
    cout << "ESC - Exit\n";
    cout << "--------------------------\n";
    cout << "Click two points to draw a line.\n";

    glutMainLoop();

    return 0;
}