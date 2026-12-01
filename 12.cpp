


































































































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
// const double PI = 3.14159265358979323846;

// typedef double Mat3[3][3];                 // a 3x3 matrix

// struct Pt { double x, y; };

// vector<Pt> original;                       // the untouched object
// vector<Pt> current;                        // the object after transformations

// bool showPivot = false;                    // draw the pivot / fixed point?
// double pivotX = 0, pivotY = 0;

// /* ---------------- MATRIX UTILITIES ---------------- */

// void setIdentity(Mat3 m) {                 // identity matrix: 1 on diagonal, 0 elsewhere
//     for (int i = 0; i < 3; i++)
//         for (int j = 0; j < 3; j++)
//             m[i][j] = (i == j) ? 1.0 : 0.0;
// }

// void multiply(Mat3 a, Mat3 b, Mat3 out) {  // out = a * b
//     Mat3 t;
//     for (int i = 0; i < 3; i++)
//         for (int j = 0; j < 3; j++) {
//             t[i][j] = 0;
//             for (int k = 0; k < 3; k++) t[i][j] += a[i][k] * b[k][j];
//         }
//     for (int i = 0; i < 3; i++)
//         for (int j = 0; j < 3; j++) out[i][j] = t[i][j];
// }

// void printMatrix(const char* name, Mat3 m) {
//     cout << "\n" << name << " =\n";
//     for (int i = 0; i < 3; i++) {
//         cout << "   | ";
//         for (int j = 0; j < 3; j++) cout << m[i][j] << "\t";
//         cout << "|\n";
//     }
// }

// /* ---------------- BASIC TRANSFORMATION MATRICES ---------------- */

// void translationMatrix(Mat3 m, double tx, double ty) {
//     setIdentity(m);
//     m[0][2] = tx;  m[1][2] = ty;
// }

// void scalingMatrix(Mat3 m, double sx, double sy) {
//     setIdentity(m);
//     m[0][0] = sx;  m[1][1] = sy;
// }

// void rotationMatrix(Mat3 m, double degrees) {   // counter-clockwise about the origin
//     double a = degrees * PI / 180.0;            // degrees -> radians
//     setIdentity(m);
//     m[0][0] =  cos(a);  m[0][1] = -sin(a);
//     m[1][0] =  sin(a);  m[1][1] =  cos(a);
// }

// /* Apply matrix M to every vertex of the current object:
//  *   x' = m00*x + m01*y + m02*1
//  *   y' = m10*x + m11*y + m12*1
//  */
// void applyMatrix(Mat3 m) {
//     for (size_t i = 0; i < current.size(); i++) {
//         double x = current[i].x, y = current[i].y;
//         current[i].x = m[0][0] * x + m[0][1] * y + m[0][2];
//         current[i].y = m[1][0] * x + m[1][1] * y + m[1][2];
//     }
// }

// /* ---------------- THE THREE TRANSFORMATIONS ---------------- */

// // i) SCALING about a fixed point (px,py).  (0,0) gives scaling about the origin.
// //    M = T(px,py) * S(sx,sy) * T(-px,-py)
// void scaleAboutPoint(double sx, double sy, double px, double py) {
//     Mat3 T1, S, T2, tmp, M;
//     translationMatrix(T1, px, py);
//     scalingMatrix(S, sx, sy);
//     translationMatrix(T2, -px, -py);
//     multiply(T1, S, tmp);
//     multiply(tmp, T2, M);
//     printMatrix("Composite scaling matrix", M);
//     applyMatrix(M);
// }

// // ii) ROTATION about an arbitrary point (px,py)
// //     Step 1: translate pivot to origin  T(-px,-py)
// //     Step 2: rotate about origin        R(theta)
// //     Step 3: translate back             T(px,py)
// //     M = T(px,py) * R(theta) * T(-px,-py)   (rightmost matrix is applied first)
// void rotateAboutPoint(double degrees, double px, double py) {
//     Mat3 T1, R, T2, tmp, M;
//     translationMatrix(T1, px, py);
//     rotationMatrix(R, degrees);
//     translationMatrix(T2, -px, -py);
//     multiply(T1, R, tmp);
//     multiply(tmp, T2, M);
//     printMatrix("Composite rotation matrix", M);
//     applyMatrix(M);
// }

// // iii) REFLECTION:  1 = X axis, 2 = Y axis, 3 = origin, 4 = line y = x
// void reflect(int type) {
//     Mat3 M;
//     setIdentity(M);
//     switch (type) {
//         case 1: M[1][1] = -1; break;                       // (x,y) -> ( x,-y)
//         case 2: M[0][0] = -1; break;                       // (x,y) -> (-x, y)
//         case 3: M[0][0] = -1; M[1][1] = -1; break;         // (x,y) -> (-x,-y)
//         case 4: M[0][0] = 0; M[0][1] = 1;                  // (x,y) -> ( y, x)
//                 M[1][0] = 1; M[1][1] = 0; break;
//     }
//     printMatrix("Reflection matrix", M);
//     applyMatrix(M);
// }

// /* ---------------- DRAWING ---------------- */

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
//     drawText("Q2", -HALF + 10,  HALF - 20);
//     drawText("Q1",  HALF - 30,  HALF - 20);
//     drawText("Q3", -HALF + 10, -HALF + 10);
//     drawText("Q4",  HALF - 30, -HALF + 10);
//     glColor3f(0.0f, 0.6f, 1.0f);  drawText("Blue = original", -HALF + 10, -HALF + 30);
//     glColor3f(1.0f, 1.0f, 0.0f);  drawText("Yellow = transformed", -HALF + 10, -HALF + 48);
// }

// void drawPolygon(const vector<Pt>& p) {
//     glBegin(GL_LINE_LOOP);                  // connect all vertices and close the shape
//     for (size_t i = 0; i < p.size(); i++) glVertex2d(p[i].x, p[i].y);
//     glEnd();
// }

// void display() {
//     glClear(GL_COLOR_BUFFER_BIT);
//     drawAxes();

//     glLineWidth(2.0f);
//     glColor3f(0.0f, 0.6f, 1.0f);            // blue = original
//     drawPolygon(original);
//     glColor3f(1.0f, 1.0f, 0.0f);            // yellow = transformed
//     drawPolygon(current);

//     if (showPivot) {                         // red dot at pivot / fixed point
//         glColor3f(1.0f, 0.0f, 0.0f);
//         glPointSize(7.0f);
//         glBegin(GL_POINTS);
//             glVertex2d(pivotX, pivotY);
//         glEnd();
//     }
//     glFlush();
// }

// /* ---------------- MENU HANDLING ---------------- */

// void reflectMenu(int id) {
//     reflect(id);
//     showPivot = false;
//     glutPostRedisplay();
// }

// void mainMenu(int id) {
//     switch (id) {
//     case 1: {                                // SCALING
//         double sx, sy, px, py;
//         cout << "\n--- SCALING ---\nEnter scale factors sx sy : ";
//         if (!(cin >> sx >> sy)) { cin.clear(); cin.ignore(1000, '\n'); return; }
//         cout << "Enter fixed point px py (0 0 = origin)   : ";
//         if (!(cin >> px >> py)) { cin.clear(); cin.ignore(1000, '\n'); return; }
//         scaleAboutPoint(sx, sy, px, py);
//         pivotX = px; pivotY = py; showPivot = true;
//         break;
//     }
//     case 2: {                                // ROTATION ABOUT ARBITRARY POINT
//         double ang, px, py;
//         cout << "\n--- ROTATION ---\nEnter angle in degrees (+ve = anticlockwise) : ";
//         if (!(cin >> ang)) { cin.clear(); cin.ignore(1000, '\n'); return; }
//         cout << "Enter pivot point px py : ";
//         if (!(cin >> px >> py)) { cin.clear(); cin.ignore(1000, '\n'); return; }
//         rotateAboutPoint(ang, px, py);
//         pivotX = px; pivotY = py; showPivot = true;
//         break;
//     }
//     case 4:                                  // RESET
//         current = original;
//         showPivot = false;
//         break;
//     case 5: exit(0);
//     }
//     glutPostRedisplay();
// }

// void keyboard(unsigned char key, int, int) {
//     if (key == 27) exit(0);
// }

// void reshape(int w, int h) {
//     glViewport(0, 0, w, h);
//     glMatrixMode(GL_PROJECTION);
//     glLoadIdentity();
//     gluOrtho2D(-HALF, HALF, -HALF, HALF);
//     glMatrixMode(GL_MODELVIEW);
//     glLoadIdentity();
// }

// int main(int argc, char** argv) {
//     // The object: a house outline in the first quadrant (5 vertices)
//     Pt v[5] = { {50, 30}, {150, 30}, {150, 100}, {100, 150}, {50, 100} };
//     for (int i = 0; i < 5; i++) original.push_back(v[i]);
//     current = original;

//     glutInit(&argc, argv);
//     glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
//     glutInitWindowSize(600, 600);
//     glutInitWindowPosition(100, 100);
//     glutCreateWindow("Assignment 4 : 2D Transformations");

//     glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

//     // Submenu must be created BEFORE the main menu that uses it
//     int sub = glutCreateMenu(reflectMenu);
//     glutAddMenuEntry("About X axis", 1);
//     glutAddMenuEntry("About Y axis", 2);
//     glutAddMenuEntry("About Origin", 3);
//     glutAddMenuEntry("About line y = x", 4);

//     glutCreateMenu(mainMenu);
//     glutAddMenuEntry("Scaling", 1);
//     glutAddMenuEntry("Rotation about arbitrary point", 2);
//     glutAddSubMenu("Reflection", sub);
//     glutAddMenuEntry("Reset", 4);
//     glutAddMenuEntry("Exit", 5);
//     glutAttachMenu(GLUT_RIGHT_BUTTON);

//     glutDisplayFunc(display);
//     glutReshapeFunc(reshape);
//     glutKeyboardFunc(keyboard);

//     cout << "Right-click in the window for the transformation menu.\n";
//     glutMainLoop();
//     return 0;
// }



/*
Start the program and initialize the OpenGL window.



Define the original object as a house using five vertices.



Store the original vertices in a vector and copy them into the current vector.



Draw the X-axis and Y-axis to divide the screen into four quadrants.



Display the original house in blue and the transformed house in yellow.



Create a right-click menu with Scaling, Rotation, Reflection, Reset and Exit options.



For Scaling:
- Enter scaling factors sx and sy.
- Enter the fixed point (px, py).
- Create translation and scaling matrices.
- Multiply the matrices to form the composite scaling matrix.
- Apply the matrix to all vertices.



For Rotation:
- Enter the rotation angle and pivot point.
- Translate the pivot point to the origin.
- Rotate the object using the rotation matrix.
- Translate the object back to its original pivot position.
- Apply the composite matrix to all vertices.



For Reflection:
- Select reflection about the X-axis, Y-axis, origin or line y = x.
- Create the corresponding reflection matrix.
- Apply the matrix to all vertices.



Display the transformed object in yellow and show the pivot point in red when applicable.



Select Reset to restore the original object.



Press ESC or select Exit to close the program.
*/