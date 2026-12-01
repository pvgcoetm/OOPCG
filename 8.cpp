
























































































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

// /* ---------------- GLOBAL VARIABLES ---------------- */

// const int HALF = 300;          // world coordinates run from -300 to +300 (both x and y)
// int winW = 600, winH = 600;    // current window size in pixels (updated in reshape())

// enum Style { SIMPLE, DOTTED, DASHED, SOLID };   // the four line styles

// struct Line {                  // one stored line: two end points + its style
//     int x1, y1, x2, y2;
//     Style style;
// };

// vector<Line> lines;            // all lines drawn so far (so we can redraw them every frame)
// Style currentStyle = SIMPLE;   // style chosen from the menu
// bool waitingForSecondClick = false;   // true after the first click
// int startX = 0, startY = 0;           // first clicked point (world coordinates)

// /* ---------------- STYLE HELPERS ---------------- */

// // Thickness of the pixel for each style
// float pointSizeFor(Style s) {
//     switch (s) {
//         case SIMPLE: return 1.0f;   // thin line
//         case DOTTED: return 3.0f;   // dots are a little bigger so they are visible
//         case DASHED: return 2.0f;
//         default:     return 4.0f;   // SOLID = thick line
//     }
// }

// // Decide whether the i-th pixel of the line should be switched ON
// bool pixelOn(Style s, int i) {
//     switch (s) {
//         case DOTTED: return (i % 6) == 0;     // 1 pixel on, 5 off   -> dots
//         case DASHED: return (i % 20) < 12;    // 12 on, 8 off        -> dashes
//         default:     return true;             // SIMPLE and SOLID: every pixel
//     }
// }

// /* ---------------- THE DDA ALGORITHM ---------------- */

// void drawDDA(int x1, int y1, int x2, int y2, Style style) {
//     float dx = x2 - x1;                 // change in x
//     float dy = y2 - y1;                 // change in y

//     // number of steps = the larger of |dx| and |dy|
//     // (so that the bigger direction moves exactly 1 pixel per step -> works for ALL slopes)
//     int steps = (int)(fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy));

//     glPointSize(pointSizeFor(style));   // attribute: size of each pixel
//     glBegin(GL_POINTS);

//     if (steps == 0) {                   // both end points are the same -> just one point
//         glVertex2i(x1, y1);
//         glEnd();
//         return;
//     }

//     float xInc = dx / steps;            // increment added to x at each step (may be negative)
//     float yInc = dy / steps;            // increment added to y at each step (may be negative)

//     float x = x1, y = y1;               // start at first end point
//     for (int i = 0; i <= steps; i++) {
//         if (pixelOn(style, i))                                   // dotted/dashed logic
//             glVertex2i((int)round(x), (int)round(y));            // plot the ROUNDED point
//         x += xInc;                                               // move to next point on the line
//         y += yInc;
//     }
//     glEnd();
// }

// /* ---------------- DRAWING HELPERS ---------------- */

// void drawText(const char* s, int x, int y) {
//     glRasterPos2i(x, y);                                  // where the text starts
//     for (; *s; s++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *s);
// }

// void drawAxes() {
//     glColor3f(0.5f, 0.5f, 0.5f);                          // grey
//     glLineWidth(1.0f);
//     glBegin(GL_LINES);
//         glVertex2i(-HALF, 0); glVertex2i(HALF, 0);        // X axis
//         glVertex2i(0, -HALF); glVertex2i(0, HALF);        // Y axis
//     glEnd();

//     drawText("Q2 (-,+)", -HALF + 10,  HALF - 20);
//     drawText("Q1 (+,+)",  HALF - 70,  HALF - 20);
//     drawText("Q3 (-,-)", -HALF + 10, -HALF + 10);
//     drawText("Q4 (+,-)",  HALF - 70, -HALF + 10);
//     drawText("(0,0)", 5, -15);
// }

// /* ---------------- CALLBACKS ---------------- */

// // DISPLAY callback: called whenever the window must be redrawn
// void display() {
//     glClear(GL_COLOR_BUFFER_BIT);       // erase everything
//     drawAxes();

//     glColor3f(1.0f, 1.0f, 0.0f);        // yellow lines
//     for (size_t i = 0; i < lines.size(); i++)
//         drawDDA(lines[i].x1, lines[i].y1, lines[i].x2, lines[i].y2, lines[i].style);

//     if (waitingForSecondClick) {        // show the first clicked point in green
//         glColor3f(0.0f, 1.0f, 0.0f);
//         glPointSize(7.0f);
//         glBegin(GL_POINTS);
//             glVertex2i(startX, startY);
//         glEnd();
//     }
//     glFlush();                          // execute all drawing commands now
// }

// // MOUSE callback: button = which button, state = pressed/released, (x,y) = window pixel
// void mouse(int button, int state, int x, int y) {
//     if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
//         // convert window coordinates (origin top-left, y down) into world coordinates
//         // (origin at centre, y up)
//         int wx = (int)round((x - winW / 2.0) * (2.0 * HALF / winW));
//         int wy = (int)round((winH / 2.0 - y) * (2.0 * HALF / winH));

//         if (!waitingForSecondClick) {            // FIRST click -> remember start point
//             startX = wx; startY = wy;
//             waitingForSecondClick = true;
//             cout << "Start point: (" << wx << ", " << wy << ")\n";
//         } else {                                 // SECOND click -> store the line
//             Line L = { startX, startY, wx, wy, currentStyle };
//             lines.push_back(L);
//             waitingForSecondClick = false;
//             cout << "End point  : (" << wx << ", " << wy << ")  -> line drawn\n";
//         }
//         glutPostRedisplay();                     // ask GLUT to call display() again
//     }
// }

// // MENU callback: id = the number given in glutAddMenuEntry
// void menu(int id) {
//     switch (id) {
//         case 1: currentStyle = SIMPLE; break;
//         case 2: currentStyle = DOTTED; break;
//         case 3: currentStyle = DASHED; break;
//         case 4: currentStyle = SOLID;  break;
//         case 5: lines.clear(); waitingForSecondClick = false; break;   // clear screen
//         case 6: exit(0);
//     }
//     glutPostRedisplay();
// }

// // KEYBOARD callback
// void keyboard(unsigned char key, int, int) {
//     if (key == 'c' || key == 'C') { lines.clear(); waitingForSecondClick = false; glutPostRedisplay(); }
//     if (key == 27) exit(0);              // 27 = ESC key
// }

// // RESHAPE callback: called when the window is created/resized
// void reshape(int w, int h) {
//     winW = w; winH = h;
//     glViewport(0, 0, w, h);              // use the whole window
//     glMatrixMode(GL_PROJECTION);         // we are now editing the projection
//     glLoadIdentity();
//     gluOrtho2D(-HALF, HALF, -HALF, HALF);   // world window: (-300..300) x (-300..300), centre = (0,0)
//     glMatrixMode(GL_MODELVIEW);
//     glLoadIdentity();
// }

// /* ---------------- MAIN ---------------- */

// int main(int argc, char** argv) {
//     glutInit(&argc, argv);                          // initialise GLUT
//     glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);    // single buffer, RGB colours
//     glutInitWindowSize(winW, winH);
//     glutInitWindowPosition(100, 100);
//     glutCreateWindow("Assignment 1 : DDA Line Drawing");

//     glClearColor(0.0f, 0.0f, 0.0f, 1.0f);           // black background

//     // Create the right-click menu
//     glutCreateMenu(menu);
//     glutAddMenuEntry("Simple Line", 1);
//     glutAddMenuEntry("Dotted Line", 2);
//     glutAddMenuEntry("Dashed Line", 3);
//     glutAddMenuEntry("Solid Line",  4);
//     glutAddMenuEntry("Clear Screen", 5);
//     glutAddMenuEntry("Exit", 6);
//     glutAttachMenu(GLUT_RIGHT_BUTTON);

//     // Register the callbacks
//     glutDisplayFunc(display);
//     glutReshapeFunc(reshape);
//     glutMouseFunc(mouse);
//     glutKeyboardFunc(keyboard);

//     cout << "Right-click to choose line style. Left-click twice to draw a line.\n";
//     glutMainLoop();                                 // never returns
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



Implement the DDA algorithm using the following steps:
- Calculate dx = x2 - x1 and dy = y2 - y1.
- Calculate steps = max(|dx|, |dy|).
- Calculate xInc = dx / steps and yInc = dy / steps.
- Initialize x and y with the starting coordinates.
- Repeat for each step and plot the rounded pixel coordinates.
- Increment x and y using xInc and yInc.
- Display pixels according to the selected line style.



Define a function drawText() to display text on the graphics screen.



Define a function drawAxes() to draw the X-axis, Y-axis, origin and four quadrant labels.



Define a display() function to clear the screen, draw the axes and display all previously drawn lines.



Define a mouse() function to accept two points using left mouse clicks.



Convert mouse coordinates into Cartesian coordinates with the origin at the centre of the screen.



Store the first click as the starting point and the second click as the ending point.



Store the completed line along with its selected style.



Define a menu() function to select Simple, Dotted, Dashed or Solid lines using the right-click menu. Also provide Clear Screen and Exit options.



Define a keyboard() function to clear the screen using C and exit using ESC.



Define a reshape() function to adjust the viewport and coordinate system whenever the window is resized.



In the main() function, initialize GLUT and create the graphics window.



Set the background colour and create the right-click menu.



Register the display, reshape, mouse and keyboard callback functions.



Start the GLUT main loop to execute the program.



Stop the program.
*/