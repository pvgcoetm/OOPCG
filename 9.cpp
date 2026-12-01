








































































































// #ifdef __APPLE__
// #include <GLUT/glut.h>
// #else
// #include <GL/glut.h>
// #endif

// #include <cmath>
// #include <cstdlib>
// #include <iostream>
// #include <vector>
// using namespace std;

// const int HALF = 300;
// int winW = 600, winH = 600;

// enum Style { SIMPLE, DOTTED, DASHED, SOLID };

// struct Line { int x1, y1, x2, y2; Style style; };

// vector<Line> lines;
// Style currentStyle = SIMPLE;
// bool waitingForSecondClick = false;
// int startX = 0, startY = 0;
// bool objectOn = false;                 // is the "object" (house) being displayed?

// /* ---------------- STYLE HELPERS ---------------- */

// float pointSizeFor(Style s) {
//     switch (s) {
//         case SIMPLE: return 1.0f;
//         case DOTTED: return 3.0f;
//         case DASHED: return 2.0f;
//         default:     return 4.0f;      // SOLID = thick
//     }
// }

// bool pixelOn(Style s, int i) {
//     switch (s) {
//         case DOTTED: return (i % 6) == 0;     // dots
//         case DASHED: return (i % 20) < 12;    // 12 on, 8 off
//         default:     return true;
//     }
// }

// /* ---------------- BRESENHAM LINE ALGORITHM ----------------
//  *  Integer arithmetic only. Handles all 8 octants:
//  *    dx, dy  = absolute differences
//  *    sx, sy  = direction of movement (+1 or -1)  -> handles negative slopes
//  *    steep   = true when |slope| > 1             -> swap roles of x and y
//  *
//  *  Decision parameter  p = 2*dy - dx   (dx = bigger delta, dy = smaller delta)
//  *     p >= 0 : step in BOTH directions (major and minor),  p = p + 2dy - 2dx
//  *     p <  0 : step only in major direction,               p = p + 2dy
//  */
// void bresenhamLine(int x1, int y1, int x2, int y2, Style style) {
//     int dx = abs(x2 - x1);
//     int dy = abs(y2 - y1);
//     int sx = (x2 >= x1) ? 1 : -1;           // moving right or left?
//     int sy = (y2 >= y1) ? 1 : -1;           // moving up or down?

//     bool steep = dy > dx;                   // steep line: |slope| > 1
//     if (steep) { int t = dx; dx = dy; dy = t; }   // swap so dx is always the larger delta

//     int p = 2 * dy - dx;                    // initial decision parameter
//     int x = x1, y = y1;

//     glPointSize(pointSizeFor(style));
//     glBegin(GL_POINTS);
//     for (int i = 0; i <= dx; i++) {         // dx = number of steps along the major axis
//         if (pixelOn(style, i)) glVertex2i(x, y);

//         if (p >= 0) {                       // time to move in the minor direction too
//             if (steep) x += sx; else y += sy;
//             p -= 2 * dx;
//         }
//         if (steep) y += sy; else x += sx;   // always move along the major direction
//         p += 2 * dy;
//     }
//     glEnd();
// }

// /* ---------------- OBJECT : A HOUSE ----------------
//  * An "object" is just a set of lines. Each edge is drawn by Bresenham.
//  */
// void drawHouse() {
//     glColor3f(0.0f, 1.0f, 1.0f);            // cyan
//     // walls (square)
//     bresenhamLine(-80, -80,  80, -80, SOLID);
//     bresenhamLine( 80, -80,  80,  40, SOLID);
//     bresenhamLine( 80,  40, -80,  40, SOLID);
//     bresenhamLine(-80,  40, -80, -80, SOLID);
//     // roof (triangle)
//     bresenhamLine(-100, 40,   0, 140, SOLID);
//     bresenhamLine(   0, 140, 100, 40, SOLID);
//     bresenhamLine( 100, 40, -100, 40, SOLID);
//     // door
//     bresenhamLine(-20, -80, -20, -10, SOLID);
//     bresenhamLine(-20, -10,  20, -10, SOLID);
//     bresenhamLine( 20, -10,  20, -80, SOLID);
//     // window
//     bresenhamLine(30, 0, 60, 0, SOLID);
//     bresenhamLine(60, 0, 60, 25, SOLID);
//     bresenhamLine(60, 25, 30, 25, SOLID);
//     bresenhamLine(30, 25, 30, 0, SOLID);
// }

// /* ---------------- DRAWING HELPERS ---------------- */

// void drawText(const char* s, int x, int y) {
//     glRasterPos2i(x, y);
//     for (; *s; s++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *s);
// }

// void drawAxes() {
//     glColor3f(0.5f, 0.5f, 0.5f);
//     glLineWidth(1.0f);
//     glBegin(GL_LINES);
//         glVertex2i(-HALF, 0); glVertex2i(HALF, 0);
//         glVertex2i(0, -HALF); glVertex2i(0, HALF);
//     glEnd();
//     drawText("Q2 (-,+)", -HALF + 10,  HALF - 20);
//     drawText("Q1 (+,+)",  HALF - 70,  HALF - 20);
//     drawText("Q3 (-,-)", -HALF + 10, -HALF + 10);
//     drawText("Q4 (+,-)",  HALF - 70, -HALF + 10);
//     drawText("(0,0)", 5, -15);
// }

// /* ---------------- CALLBACKS ---------------- */

// void display() {
//     glClear(GL_COLOR_BUFFER_BIT);
//     drawAxes();

//     glColor3f(1.0f, 1.0f, 0.0f);
//     for (size_t i = 0; i < lines.size(); i++)
//         bresenhamLine(lines[i].x1, lines[i].y1, lines[i].x2, lines[i].y2, lines[i].style);

//     if (objectOn) drawHouse();

//     if (waitingForSecondClick) {
//         glColor3f(0.0f, 1.0f, 0.0f);
//         glPointSize(7.0f);
//         glBegin(GL_POINTS);
//             glVertex2i(startX, startY);
//         glEnd();
//     }
//     glFlush();
// }

// void mouse(int button, int state, int x, int y) {
//     if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
//         // window coords (top-left origin) -> world coords (centre origin)
//         int wx = (int)round((x - winW / 2.0) * (2.0 * HALF / winW));
//         int wy = (int)round((winH / 2.0 - y) * (2.0 * HALF / winH));

//         if (!waitingForSecondClick) {
//             startX = wx; startY = wy;
//             waitingForSecondClick = true;
//             cout << "Start point: (" << wx << ", " << wy << ")\n";
//         } else {
//             Line L = { startX, startY, wx, wy, currentStyle };
//             lines.push_back(L);
//             waitingForSecondClick = false;
//             cout << "End point  : (" << wx << ", " << wy << ")\n";
//         }
//         glutPostRedisplay();
//     }
// }

// void menu(int id) {
//     switch (id) {
//         case 1: currentStyle = SIMPLE; break;
//         case 2: currentStyle = DOTTED; break;
//         case 3: currentStyle = DASHED; break;
//         case 4: currentStyle = SOLID;  break;
//         case 5: objectOn = !objectOn;  break;                     // toggle the house
//         case 6: lines.clear(); objectOn = false; waitingForSecondClick = false; break;
//         case 7: exit(0);
//     }
//     glutPostRedisplay();
// }

// void keyboard(unsigned char key, int, int) {
//     if (key == 'c' || key == 'C') {
//         lines.clear(); objectOn = false; waitingForSecondClick = false;
//         glutPostRedisplay();
//     }
//     if (key == 27) exit(0);
// }

// void reshape(int w, int h) {
//     winW = w; winH = h;
//     glViewport(0, 0, w, h);
//     glMatrixMode(GL_PROJECTION);
//     glLoadIdentity();
//     gluOrtho2D(-HALF, HALF, -HALF, HALF);
//     glMatrixMode(GL_MODELVIEW);
//     glLoadIdentity();
// }

// int main(int argc, char** argv) {
//     glutInit(&argc, argv);
//     glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
//     glutInitWindowSize(winW, winH);
//     glutInitWindowPosition(100, 100);
//     glutCreateWindow("Assignment 2 : Bresenham Line Drawing");

//     glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

//     glutCreateMenu(menu);
//     glutAddMenuEntry("Simple Line", 1);
//     glutAddMenuEntry("Dotted Line", 2);
//     glutAddMenuEntry("Dashed Line", 3);
//     glutAddMenuEntry("Solid Line",  4);
//     glutAddMenuEntry("Draw Object (House) ON/OFF", 5);
//     glutAddMenuEntry("Clear Screen", 6);
//     glutAddMenuEntry("Exit", 7);
//     glutAttachMenu(GLUT_RIGHT_BUTTON);

//     glutDisplayFunc(display);
//     glutReshapeFunc(reshape);
//     glutMouseFunc(mouse);
//     glutKeyboardFunc(keyboard);

//     cout << "Right-click to choose style / object. Left-click twice to draw a line.\n";
//     glutMainLoop();
//     return 0;
// }











/*
Start the program.



Include the required header files: GL/glut.h, iostream, cmath, cstdlib and vector.



Initialize the window size, line style and mouse click variables.



Define an enumeration Style to represent four line types: Simple, Dotted, Dashed and Solid.



Define a structure Line to store the starting point, ending point and line style.



Define a function pointSizeFor() to set the thickness of each line style.



Define a function pixelOn() to decide which pixels should be displayed for dotted and dashed lines.



Implement the Bresenham Line Drawing Algorithm:
- Calculate dx = |x2 - x1| and dy = |y2 - y1|.
- Calculate the direction of movement using sx and sy.
- Check whether the line is steep. If yes, swap dx and dy.
- Calculate the initial decision parameter: p = 2dy - dx.
- Start from the first point and repeat for each step.
- Plot pixels according to the selected line style.
- If p >= 0, move in both major and minor directions and update the decision parameter.
- Otherwise, move only in the major direction and update the decision parameter.
- Continue until the ending point is reached.



Define a function drawHouse() to draw a house using Bresenham lines. Draw its walls, roof, door and window.



Define a function drawText() to display text on the graphics screen.



Define a function drawAxes() to draw the X-axis, Y-axis, origin and four quadrant labels.



Define a display() function to clear the screen, draw the axes, display all stored lines and draw the house when Object Mode is ON.



Define a mouse() function to accept two points using left mouse clicks.



Convert mouse coordinates into Cartesian coordinates with the origin at the centre of the screen.



Store the first click as the starting point and the second click as the ending point.



Store the completed line along with its selected style.



Define a menu() function to select Simple, Dotted, Dashed or Solid lines using the right-click menu.



Provide additional menu options to display or hide the house, clear the screen and exit.



Define a keyboard() function to clear the screen using C and exit using ESC.



Define a reshape() function to adjust the viewport and coordinate system whenever the window is resized.



In the main() function, initialize GLUT and create the graphics window.



Set the background colour and create the right-click menu.



Register the display, reshape, mouse and keyboard callback functions.



Start the GLUT main loop to execute the program.



Stop the program.
*/