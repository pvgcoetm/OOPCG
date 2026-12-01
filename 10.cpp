





























































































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

// enum Mode { MODE_CIRCLE, MODE_FLOWER };
// Mode mode = MODE_CIRCLE;

// struct Shape { Mode type; int cx, cy, r; };   // a stored circle / flower
// vector<Shape> shapes;

// bool waitingForSecondClick = false;
// int cx0 = 0, cy0 = 0;                          // centre clicked first (circle mode)

// /* ---------------- 8-WAY SYMMETRY ----------------
//  * If (x,y) is on a circle centred at (xc,yc), then so are these 8 points.
//  * (Must be called between glBegin(GL_POINTS) and glEnd().)
//  */
// void plotCirclePoints(int xc, int yc, int x, int y) {
//     glVertex2i(xc + x, yc + y);
//     glVertex2i(xc - x, yc + y);
//     glVertex2i(xc + x, yc - y);
//     glVertex2i(xc - x, yc - y);
//     glVertex2i(xc + y, yc + x);
//     glVertex2i(xc - y, yc + x);
//     glVertex2i(xc + y, yc - x);
//     glVertex2i(xc - y, yc - x);
// }

// /* ---------------- BRESENHAM CIRCLE ----------------
//  * Start at the top of the circle (0, r).
//  * Decision parameter  d = 3 - 2r
//  *   d <  0 : next pixel is (x+1, y)      ->  d = d + 4x + 6
//  *   d >= 0 : next pixel is (x+1, y-1)    ->  d = d + 4(x - y) + 10
//  * Repeat while x <= y (that is one octant = 45 degrees of arc).
//  */
// void bresenhamCircle(int xc, int yc, int r) {
//     int x = 0, y = r;
//     int d = 3 - 2 * r;

//     glPointSize(2.0f);
//     glBegin(GL_POINTS);
//     while (x <= y) {
//         plotCirclePoints(xc, yc, x, y);     // plot 8 symmetric points
//         if (d < 0) {
//             d = d + 4 * x + 6;              // choose (x+1, y)
//         } else {
//             d = d + 4 * (x - y) + 10;       // choose (x+1, y-1)
//             y--;
//         }
//         x++;
//     }
//     glEnd();
// }

// /* ---------------- OBJECT : FLOWER PATTERN ----------------
//  * Everything is centred on the origin, so the picture is symmetric and
//  * appears in all four quadrants.
//  */
// void drawFlower(int R) {
//     int d = (int)(R * 0.7);                 // offset of the diagonal circles

//     glColor3f(1.0f, 1.0f, 0.0f);            // yellow: main circle and inner circle
//     bresenhamCircle(0, 0, R);
//     bresenhamCircle(0, 0, R / 2);

//     glColor3f(0.0f, 1.0f, 1.0f);            // cyan: four petals on the axes
//     bresenhamCircle( R, 0, R / 2);
//     bresenhamCircle(-R, 0, R / 2);
//     bresenhamCircle( 0,  R, R / 2);
//     bresenhamCircle( 0, -R, R / 2);

//     glColor3f(1.0f, 0.0f, 1.0f);            // magenta: four small circles, one in each quadrant
//     bresenhamCircle( d,  d, R / 4);
//     bresenhamCircle(-d,  d, R / 4);
//     bresenhamCircle(-d, -d, R / 4);
//     bresenhamCircle( d, -d, R / 4);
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

//     for (size_t i = 0; i < shapes.size(); i++) {
//         if (shapes[i].type == MODE_CIRCLE) {
//             glColor3f(1.0f, 1.0f, 0.0f);
//             bresenhamCircle(shapes[i].cx, shapes[i].cy, shapes[i].r);
//         } else {
//             drawFlower(shapes[i].r);
//         }
//     }

//     if (waitingForSecondClick) {            // show the chosen centre in green
//         glColor3f(0.0f, 1.0f, 0.0f);
//         glPointSize(7.0f);
//         glBegin(GL_POINTS);
//             glVertex2i(cx0, cy0);
//         glEnd();
//     }
//     glFlush();
// }

// void mouse(int button, int state, int x, int y) {
//     if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
//         int wx = (int)round((x - winW / 2.0) * (2.0 * HALF / winW));
//         int wy = (int)round((winH / 2.0 - y) * (2.0 * HALF / winH));

//         if (mode == MODE_CIRCLE) {
//             if (!waitingForSecondClick) {            // click 1 : centre
//                 cx0 = wx; cy0 = wy;
//                 waitingForSecondClick = true;
//                 cout << "Centre: (" << wx << ", " << wy << ")\n";
//             } else {                                  // click 2 : radius = distance to centre
//                 int r = (int)round(sqrt((double)(wx - cx0) * (wx - cx0) +
//                                         (double)(wy - cy0) * (wy - cy0)));
//                 Shape s; s.type = MODE_CIRCLE; s.cx = cx0; s.cy = cy0; s.r = r;
//                 shapes.push_back(s);
//                 waitingForSecondClick = false;
//                 cout << "Radius = " << r << "\n";
//             }
//         } else {                                      // flower: radius = distance from origin
//             int R = (int)round(sqrt((double)wx * wx + (double)wy * wy));
//             Shape s; s.type = MODE_FLOWER; s.cx = 0; s.cy = 0; s.r = R;
//             shapes.push_back(s);
//             cout << "Flower with R = " << R << "\n";
//         }
//         glutPostRedisplay();
//     }
// }

// void menu(int id) {
//     switch (id) {
//         case 1: mode = MODE_CIRCLE; waitingForSecondClick = false; break;
//         case 2: mode = MODE_FLOWER; waitingForSecondClick = false; break;
//         case 3: shapes.clear(); waitingForSecondClick = false; break;
//         case 4: exit(0);
//     }
//     glutPostRedisplay();
// }

// void keyboard(unsigned char key, int, int) {
//     if (key == 'c' || key == 'C') { shapes.clear(); waitingForSecondClick = false; glutPostRedisplay(); }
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
//     glutCreateWindow("Assignment 3 : Bresenham Circle Drawing");

//     glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

//     glutCreateMenu(menu);
//     glutAddMenuEntry("Mode: Circle (click centre, then radius point)", 1);
//     glutAddMenuEntry("Mode: Flower object (click once, radius = distance from origin)", 2);
//     glutAddMenuEntry("Clear Screen", 3);
//     glutAddMenuEntry("Exit", 4);
//     glutAttachMenu(GLUT_RIGHT_BUTTON);

//     glutDisplayFunc(display);
//     glutReshapeFunc(reshape);
//     glutMouseFunc(mouse);
//     glutKeyboardFunc(keyboard);

//     cout << "Right-click for the menu.\n";
//     glutMainLoop();
//     return 0;
// }


/*
Start the program and initialize the OpenGL window.



Set the window size to 600 × 600 pixels.



Draw the X-axis and Y-axis to divide the screen into four quadrants.



Implement Bresenham's Circle Drawing Algorithm:
- Initialize x = 0, y = r and decision parameter d = 3 - 2*r.
- Plot 8 symmetrical points of the circle.
- If d < 0, update d = d + 4*x + 6.
- Otherwise, update d = d + 4*(x-y) + 10 and decrease y by 1.
- Increase x by 1.
- Repeat until x > y.



Implement the drawFlower() function:
- Draw one large circle and one inner circle at the origin.
- Draw four circles on the positive and negative X and Y axes.
- Draw four smaller circles diagonally, one in each quadrant.



Display the right-click menu with Circle, Flower, Clear Screen and Exit options.



If Circle mode is selected:
- Click once to select the centre.
- Click again to select a point on the circumference.
- Calculate the radius using the distance formula.
- Draw the circle using Bresenham's Circle Drawing Algorithm.



If Flower mode is selected:
- Click once anywhere on the screen.
- Calculate the distance of the clicked point from the origin.
- Use this distance as the flower's radius.
- Draw the flower pattern using multiple circles.



Store the drawn circles and flowers in a vector so they remain visible after screen refresh.



Press C to clear all drawings.



Press ESC or select Exit from the menu to close the program.



Repeat the process until the user exits
*/