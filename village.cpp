// windows.h not required for this cross-platform GLUT program; removed to avoid includePath/IntelliSense errors
#include <GL/glut.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdbool.h> // Required for boolean definitions

// ============================================
// GLOBAL VARIABLES
// ============================================
float birdX = 100, birdY = 400, birdSpeed = 0.5;
float birdWingState = 0.0, birdFlapSpeed = 0.25;
float bx = 10; // Boat
float ax = 5;  // Cloud
float timeOfDay = 0.0; // 0.0 = Day, 0.8 = Night
bool isAnimate = true;

// --- RAIN & RAINBOW VARIABLES ---
bool isRaining = false;
#define RAIN_COUNT 200
float rainX[RAIN_COUNT];
float rainY[RAIN_COUNT];
float rainSpeed[RAIN_COUNT];

// New Rainbow State Variables
bool showRainbow = false;
int rainbowTimer = 0;

// Duck Variables
float duckX;
float duckSpeed = 0.3;
#define BABY_DUCK_COUNT 3
float babyDuckX[BABY_DUCK_COUNT];
float babyDuckY[BABY_DUCK_COUNT] = {105, 95, 100};

#define STAR_COUNT 50
float starX[STAR_COUNT], starY[STAR_COUNT];

// ============================================
// INITIALIZATION
// ============================================
void initStars()
{
    for (int i = 0; i < STAR_COUNT; i++)
    {
        starX[i] = rand() % 500;
        starY[i] = 350 + rand() % 150;
    }
}

void initRain()
{
    for (int i = 0; i < RAIN_COUNT; i++)
    {
        rainX[i] = rand() % 500;
        rainY[i] = rand() % 500;
        rainSpeed[i] = 5 + (rand() % 5);
    }
}

void init(void)
{
    glClearColor(0.0, 0.9, 0.9, 0.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
    initStars();
    initRain();

    // Initialize Duck Positions
    duckX = 350.0;
    for(int i = 0; i < BABY_DUCK_COUNT; i++)
    {
        babyDuckX[i] = duckX - (i + 1) * 25.0;
    }
}

// ============================================
// ALGORITHMS & HELPERS
// ============================================

void bresenhamLine(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    glBegin(GL_POINTS);
    while (true)
    {
        glVertex2i(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy)
        {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            y1 += sy;
        }
    }
    glEnd();
}

// Standard Polygon Circle/Ellipse
void sun(GLfloat rx, GLfloat ry, GLfloat cx, GLfloat cy)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 360; i += 10) // Increased step for performance
    {
        float angle = i * 3.1416 / 180;
        float x = rx * cos(angle);
        float y = ry * sin(angle);
        glVertex2f((x + cx), (y + cy));
    }
    glEnd();
}

// Helper to decide if rainbow should appear
void triggerRainbowCheck()
{
    // Show rainbow only if rain just stopped AND it is daytime
    if (!isRaining && timeOfDay < 0.5)
    {
        showRainbow = true;
        rainbowTimer = 300; // Set timer for ~6 seconds (300 * 20ms)
    }
    else
    {
        // If it started raining again, or became night, hide rainbow immediately
        showRainbow = false;
    }
}


// ============================================
// OBJECTS
// ============================================

void drawRain()
{
    if (isRaining)
    {
        glColor3ub(180, 180, 220);
        glLineWidth(1.0);
        glBegin(GL_LINES);
        for (int i = 0; i < RAIN_COUNT; i++)
        {
            glVertex2f(rainX[i], rainY[i]);
            glVertex2f(rainX[i], rainY[i] - 10);
        }
        glEnd();
    }
}

void shearedGrass(float x, float y)
{
    glPushMatrix();
    glTranslatef(x, y, 0);
    GLfloat shear[] = { 1.0f, 0.0f, 0.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
    glMultMatrixf(shear);
    glColor3ub(34, 139, 34);
    glBegin(GL_TRIANGLES);
    glVertex2f(0, 0);
    glVertex2f(2, 10);
    glVertex2f(4, 0);
    glVertex2f(4, 0);
    glVertex2f(6, 12);
    glVertex2f(8, 0);
    glEnd();
    glPopMatrix();
}

void clouds(GLubyte r, GLubyte g, GLubyte b)
{
    glPushMatrix();
    glTranslatef(ax, 0, 0);
    glColor3ub(r, g, b);
    sun(20, 30, 460, 460);
    sun(15, 20, 445, 460);
    sun(15, 20, 475, 460);
    sun(20, 30, 390, 420);
    sun(15, 20, 405, 420);
    sun(15, 20, 375, 420);
    sun(25, 35, 120, 440);
    sun(20, 25, 100, 440);
    sun(20, 25, 140, 440);
    sun(22, 32, 280, 470);
    sun(18, 22, 260, 470);
    sun(18, 22, 300, 470);
    sun(18, 28, 40, 410);
    sun(15, 18, 25, 410);
    sun(15, 18, 55, 410);
    glPopMatrix();
}

void boat()
{
    glPushMatrix();
    glTranslatef(bx, 0, 0);
    glColor3ub(0, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2d(325, 220);
    glVertex2d(400, 220);
    glVertex2d(425, 250);
    glVertex2d(300, 250);
    glEnd();
    glColor3ub(205, 133, 63);
    glBegin(GL_POLYGON);
    glVertex2d(325, 250);
    glVertex2d(400, 250);
    glVertex2d(390, 280);
    glVertex2d(335, 280);
    glEnd();
    glColor3ub(160, 82, 45);
    glBegin(GL_POLYGON);
    glVertex2d(360, 280);
    glVertex2d(370, 280);
    glVertex2d(370, 310);
    glVertex2d(360, 310);
    glEnd();
    glColor3ub(128, 0, 128);
    glBegin(GL_POLYGON);
    glVertex2d(335, 290);
    glVertex2d(390, 290);
    glVertex2d(390, 375);
    glVertex2d(335, 375);
    glEnd();
    glPopMatrix();
}

void bambooBridge()
{
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(250, 160);
    glVertex2d(405, 160);
    glVertex2d(410, 170);
    glVertex2d(245, 170);
    glEnd();
    glColor3ub(160, 82, 45);
    for (int x = 265; x <= 385; x += 15) bresenhamLine(x, 160, x, 180);
    for (int y = 165; y <= 175; y += 5) bresenhamLine(260, y, 390, y);
}

void rainbow(GLfloat cx, GLfloat cy, GLfloat radius)
{
    GLfloat colors[7][3] = { {1.0, 0.0, 0.0}, {1.0, 0.5, 0.0}, {1.0, 1.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}, {0.29, 0.0, 0.51}, {0.56, 0.0, 1.0} };
    for (int j = 0; j < 7; j++)
    {
        glColor3f(colors[j][0], colors[j][1], colors[j][2]);
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= 180; i+=2)
        {
            float angle = i * 3.1416 / 180;
            float x = (radius - j * 5) * cos(angle);
            float y = (radius - j * 5) * sin(angle);
            glVertex2f(cx + x, cy + y);
        }
        glEnd();
    }
}

// --- NEW REALISTIC HEN ---
void hen(float cx, float cy)
{
    float baseY = cy + 5; // Adjust base so cx,cy is near feet area
    glPushMatrix();
    glTranslatef(cx, baseY, 0);

    // Main Body (Speckled brown/tan - sitting shape)
    glColor3ub(160, 110, 60);
    glBegin(GL_POLYGON);
    // Tail feathers sticking up
    glVertex2f(-12, 8);
    glVertex2f(-15, 14);
    glVertex2f(-10, 16);
    glVertex2f(-8, 12);
    // Back curve
    glVertex2f(0, 14);
    glVertex2f(6, 16);
    // Neck base
    glVertex2f(10, 12);
    // Breast down to ground contour
    glVertex2f(12, 4);
    glVertex2f(8, -2);
    glVertex2f(-8, -2);
    glEnd();

    // Head (Lighter tan oval)
    glColor3ub(180, 130, 80);
    sun(5, 6, 10, 18);

    // Comb (Red fleshy crest on head)
    glColor3ub(220, 20, 20);
    glBegin(GL_POLYGON);
    glVertex2f(7, 22);
    glVertex2f(9, 25);
    glVertex2f(11, 24);
    glVertex2f(13, 25);
    glVertex2f(14, 21);
    glEnd();

    // Beak (Orange triangle)
    glColor3ub(255, 140, 0);
    glBegin(GL_TRIANGLES);
    glVertex2f(14, 18);
    glVertex2f(18, 17);
    glVertex2f(14, 16);
    glEnd();

    // Wattle (Red stuff under beak)
    glColor3ub(220, 20, 20);
    sun(2, 3, 14, 14);

    // Eye (Black dot)
    glColor3ub(0,0,0);
    glPointSize(2.0);
    glBegin(GL_POINTS);
    glVertex2f(11, 19);
    glEnd();
    glPointSize(1.0);

    glPopMatrix();
}

// --- NEW REALISTIC DUCK (Used for Mother and Baby with scale) ---
void realisticDuck(float cx, float cy, float scale)
{
    glPushMatrix();
    glTranslatef(cx, cy, 0);
    glScalef(scale, scale, 1.0f);

    // Main Body and Head (Yellow-Orange profile)
    glColor3ub(255, 200, 0);
    glBegin(GL_POLYGON);
    // Tail area
    glVertex2f(-8, 2);
    glVertex2f(-10, 6);
    glVertex2f(-7, 8);
    // Back curving up to neck
    glVertex2f(0, 6);
    glVertex2f(5, 8);
    glVertex2f(7, 14);
    // Head shape
    glVertex2f(10, 15);
    glVertex2f(13, 13);
    glVertex2f(12, 10);
    // Neck down to breast
    glVertex2f(8, 4);
    glVertex2f(5, 0);
    // Waterline base
    glVertex2f(-5, 0);
    glEnd();

    // Wing detail (Slightly darker yellow)
    glColor3ub(230, 180, 0);
    glBegin(GL_POLYGON);
    glVertex2f(-6, 3);
    glVertex2f(-2, 5);
    glVertex2f(3, 3);
    glVertex2f(-1, 1);
    glEnd();

    // Beak (Orange)
    glColor3ub(255, 100, 0);
    glBegin(GL_TRIANGLES);
    glVertex2f(13, 12);
    glVertex2f(17, 13);
    glVertex2f(13, 14);
    glEnd();

    // Eye (Black)
    glColor3ub(0,0,0);
    glPointSize(2.0 * scale); // Scale eye dot relative to body
    glBegin(GL_POINTS);
    glVertex2f(10.5, 12.5);
    glEnd();
    glPointSize(1.0);

    glPopMatrix();
}


void drawBird(float x, float y, float size, float wingOffset)
{
    glColor3ub(0, 0, 0);
    glLineWidth(2.0);
    glBegin(GL_LINE_STRIP);
    glVertex2f(x - size, y + wingOffset);
    glVertex2f(x, y);
    glVertex2f(x + size, y + wingOffset);
    glEnd();
    glLineWidth(1.0);
}

void birds()
{
    float currentWingOffset = sin(birdWingState) * 8.0;
    float bodyBob = sin(birdWingState + 1.5) * 3.0;
    drawBird(birdX, birdY + bodyBob, 15, currentWingOffset);
    drawBird(birdX - 25, birdY - 10 + bodyBob, 12, currentWingOffset * 0.9);
    drawBird(birdX - 50, birdY - 20 + bodyBob, 10, currentWingOffset * 0.8);
}

void sheep(float cx, float cy)
{
    glColor3ub(245, 245, 245);
    sun(14, 13, cx, cy);
    sun(12, 12, cx - 8, cy + 4);
    sun(12, 12, cx + 6, cy + 5);
    sun(11, 11, cx - 10, cy - 5);
    sun(11, 11, cx + 5, cy - 6);
    sun(9, 9, cx - 14, cy);
    float headX = cx + 16;
    float headY = cy + 2;
    glPushMatrix();
    glTranslatef(headX, headY, 0);
    glRotatef(-10, 0, 0, 1);
    glColor3ub(40, 40, 40);
    sun(8, 6, 0, 0);
    sun(5, 4, 5, -1);
    glColor3ub(245, 245, 245);
    sun(4, 3, -2, 5);
    glColor3ub(255, 255, 255);
    glPointSize(2.0);
    glBegin(GL_POINTS);
    glVertex2f(2, 1);
    glEnd();
    glPointSize(1.0);
    glColor3ub(40, 40, 40);
    glBegin(GL_POLYGON);
    glVertex2f(-2, 2);
    glVertex2f(-4, 4);
    glVertex2f(-8, 0);
    glVertex2f(-4, -1);
    glEnd();
    glPopMatrix();
    glColor3ub(40, 40, 40);
    glLineWidth(4.0);
    glBegin(GL_LINES);
    glVertex2f(cx + 8, cy - 8);
    glVertex2f(cx + 8, cy - 18);
    glVertex2f(cx + 2, cy - 8);
    glVertex2f(cx + 2, cy - 17);
    glVertex2f(cx - 8, cy - 8);
    glVertex2f(cx - 8, cy - 18);
    glVertex2f(cx - 14, cy - 6);
    glVertex2f(cx - 14, cy - 17);
    glEnd();
    glLineWidth(1.0);
    glColor3ub(10, 10, 10);
    glBegin(GL_QUADS);
    glVertex2f(cx + 6, cy - 18);
    glVertex2f(cx + 10, cy - 18);
    glVertex2f(cx + 10, cy - 20);
    glVertex2f(cx + 6, cy - 20);
    glVertex2f(cx + 0, cy - 17);
    glVertex2f(cx + 4, cy - 17);
    glVertex2f(cx + 4, cy - 19);
    glVertex2f(cx + 0, cy - 19);
    glVertex2f(cx - 10, cy - 18);
    glVertex2f(cx - 6, cy - 18);
    glVertex2f(cx - 6, cy - 20);
    glVertex2f(cx - 10, cy - 20);
    glVertex2f(cx - 16, cy - 17);
    glVertex2f(cx - 12, cy - 17);
    glVertex2f(cx - 12, cy - 19);
    glVertex2f(cx - 16, cy - 19);
    glEnd();
}

void flower(GLfloat x, GLfloat y)
{
    glColor3ub(34, 139, 34);
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 2, y);
    glVertex2f(x + 2, y + 20);
    glVertex2f(x, y + 20);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(x, y + 10);
    glVertex2f(x - 5, y + 15);
    glVertex2f(x + 2, y + 15);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(x + 2, y + 12);
    glVertex2f(x + 7, y + 17);
    glVertex2f(x + 2, y + 17);
    glEnd();
    glColor3ub(255, 0, 0);
    sun(5, 5, x + 1, y + 22);
}

void stone(GLfloat x, GLfloat y, GLfloat rx, GLfloat ry)
{
    glColor3ub(169, 169, 169);
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 360; i+=10)
    {
        float angle = i * 3.1416 / 180;
        float px = rx * cos(angle);
        float py = ry * sin(angle);
        glVertex2f(x + px, y + py);
    }
    glEnd();
}

void farmland(GLfloat x, GLfloat y, GLfloat width, GLfloat height)
{
    glColor3ub(189, 183, 107);
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    glColor3ub(34, 139, 34);
    for (int i = 0; i < width; i += 10)
    {
        glBegin(GL_POLYGON);
        glVertex2f(x + i, y);
        glVertex2f(x + i + 3, y);
        glVertex2f(x + i + 3, y + height);
        glVertex2f(x + i, y + height);
        glEnd();
    }
}

void cropsInField(GLfloat x, GLfloat y, GLfloat width, GLfloat height)
{
    for (int i = 10; i < width; i += 20)
    {
        for (int j = 10; j < height; j += 15)
        {
            glColor3ub(34, 139, 34);
            glBegin(GL_LINES);
            glVertex2f(x + i, y + j);
            glVertex2f(x + i, y + j + 8);
            glEnd();
            glColor3ub(0, 200, 0);
            sun(3, 3, x + i, y + j + 8);
        }
    }
}

void farmer(GLfloat cx, float cy)
{
    glColor3ub(0, 0, 139);
    glBegin(GL_POLYGON);
    glVertex2f(cx - 4, cy);
    glVertex2f(cx - 1, cy);
    glVertex2f(cx + 1, cy + 12);
    glVertex2f(cx - 3, cy + 12);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(cx + 2, cy);
    glVertex2f(cx + 5, cy);
    glVertex2f(cx + 4, cy + 12);
    glVertex2f(cx + 0, cy + 12);
    glEnd();
    glPushMatrix();
    glTranslatef(cx, cy + 12, 0);
    glRotatef(-35, 0, 0, 1);
    glColor3ub(178, 34, 34);
    glBegin(GL_POLYGON);
    glVertex2f(-4, 0);
    glVertex2f(4, 0);
    glVertex2f(3, 14);
    glVertex2f(-3, 14);
    glEnd();
    glColor3ub(255, 224, 189);
    sun(4, 5, 0, 17);
    glColor3ub(218, 165, 32);
    glBegin(GL_POLYGON);
    glVertex2f(-7, 18);
    glVertex2f(7, 18);
    glVertex2f(6, 20);
    glVertex2f(-6, 20);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(-3, 20);
    glVertex2f(3, 20);
    glVertex2f(2, 24);
    glVertex2f(-2, 24);
    glEnd();
    glColor3ub(178, 34, 34);
    glBegin(GL_POLYGON);
    glVertex2f(3, 13);
    glVertex2f(12, 2);
    glVertex2f(14, 4);
    glVertex2f(4, 15);
    glEnd();
    glPopMatrix();
    glColor3ub(139, 69, 19);
    glLineWidth(3.0);
    glBegin(GL_LINES);
    glVertex2f(cx + 10, cy + 12);
    glVertex2f(cx + 18, cy);
    glEnd();
    glLineWidth(1.0);
    glColor3ub(105, 105, 105);
    glBegin(GL_POLYGON);
    glVertex2f(cx + 16, cy);
    glVertex2f(cx + 22, cy);
    glVertex2f(cx + 20, cy + 5);
    glVertex2f(cx + 18, cy + 5);
    glEnd();
}

void drawStars()
{
    glColor3ub(255, 255, 255);
    for (int i = 0; i < STAR_COUNT; i++)
    {
        sun(1, 1, starX[i], starY[i]);
    }
}

void drawHouse(float x, float y)
{
    glColor3ub(210, 105, 30);
    glBegin(GL_POLYGON);
    glVertex2d(x+100, y+220);
    glVertex2d(x+200, y+220);
    glVertex2d(x+175, y+270);
    glVertex2d(x+130, y+270);
    glEnd();
    glColor3ub(244, 164, 96);
    glBegin(GL_POLYGON);
    glVertex2d(x+100, y+170);
    glVertex2d(x+185, y+170);
    glVertex2d(x+185, y+220);
    glVertex2d(x+100, y+220);
    glEnd();
    glColor3ub(160, 82, 45);
    glBegin(GL_POLYGON);
    glVertex2d(x+100, y+170);
    glVertex2d(x+190, y+170);
    glVertex2d(x+190, y+160);
    glVertex2d(x+100, y+160);
    glEnd();
    glColor3ub(160, 82, 45);
    glBegin(GL_POLYGON);
    glVertex2d(x+140, y+170);
    glVertex2d(x+165, y+170);
    glVertex2d(x+165, y+200);
    glVertex2d(x+140, y+200);
    glEnd();
    glColor3ub(160, 82, 45);
    glBegin(GL_POLYGON);
    glVertex2d(x+0, y+220);
    glVertex2d(x+135, y+220);
    glVertex2d(x+110, y+270);
    glVertex2d(x+25, y+270);
    glEnd();
    glColor3ub(255, 222, 173);
    glBegin(GL_POLYGON);
    glVertex2d(x+10, y+220);
    glVertex2d(x+50, y+220);
    glVertex2d(x+25, y+255);
    glEnd();
    glColor3ub(255, 222, 173);
    glBegin(GL_POLYGON);
    glVertex2d(x+10, y+150);
    glVertex2d(x+50, y+150);
    glVertex2d(x+50, y+220);
    glVertex2d(x+10, y+220);
    glEnd();
    glColor3ub(222, 184, 135);
    glBegin(GL_POLYGON);
    glVertex2d(x+50, y+150);
    glVertex2d(x+125, y+150);
    glVertex2d(x+125, y+220);
    glVertex2d(x+50, y+220);
    glEnd();
    glColor3ub(160, 82, 45);
    glBegin(GL_POLYGON);
    glVertex2d(x+10, y+150);
    glVertex2d(x+125, y+150);
    glVertex2d(x+125, y+140);
    glVertex2d(x+10, y+140);
    glEnd();
    glColor3ub(160, 82, 45);
    glBegin(GL_POLYGON);
    glVertex2d(x+75, y+150);
    glVertex2d(x+95, y+150);
    glVertex2d(x+95, y+195);
    glVertex2d(x+75, y+195);
    glEnd();
    glColor3ub(160, 82, 45);
    glBegin(GL_POLYGON);
    glVertex2d(x+20, y+200);
    glVertex2d(x+35, y+200);
    glVertex2d(x+35, y+175);
    glVertex2d(x+20, y+175);
    glEnd();
}

// --- NEW TREE FUNCTION ---
void tree(float x, float y)
{
    // Trunk
    glColor3ub(139, 69, 19); // SaddleBrown
    glBegin(GL_POLYGON);
    glVertex2f(x - 5, y);
    glVertex2f(x + 5, y);
    glVertex2f(x + 5, y + 50);
    glVertex2f(x - 5, y + 50);
    glEnd();

    // Leaves
    glColor3ub(34, 139, 34); // ForestGreen
    sun(25, 25, x, y + 50); // Center
    sun(20, 20, x - 15, y + 45); // Left
    sun(20, 20, x + 15, y + 45); // Right
    sun(15, 15, x, y + 65); // Top
}

// ============================================
// LOGIC & DISPLAY
// ============================================
void keyboard(unsigned char key, int x, int y)
{
    if (key == 'd' || key == 'D')
    {
        bool wasRaining = isRaining;
        timeOfDay = 0.0;
        isRaining = false;
        if(wasRaining) triggerRainbowCheck(); // Check if rainbow should show on transition to day
    }
    else if (key == 'n' || key == 'N')
    {
        timeOfDay = 0.8;
        isRaining = false;
        triggerRainbowCheck(); // Will hide rainbow if going to night
    }
    else if (key == ' ') isAnimate = !isAnimate;
    else if (key == 'r' || key == 'R')
    {
        isRaining = !isRaining;
        triggerRainbowCheck(); // Check if rainbow should show after toggling rain
    }
    glutPostRedisplay();
}

void update(int value)
{
    if (isAnimate)
    {
        birdWingState += birdFlapSpeed;
        if(birdWingState > 6.283185) birdWingState -= 6.283185;

        if (isRaining)
        {
            for (int i = 0; i < RAIN_COUNT; i++)
            {
                rainY[i] -= rainSpeed[i];
                if (rainY[i] < 0)
                {
                    rainY[i] = 500;
                    rainX[i] = rand() % 500;
                }
            }
        }

        // --- RAINBOW TIMER LOGIC ---
        if (showRainbow)
        {
            rainbowTimer--;
            if (rainbowTimer <= 0)
            {
                showRainbow = false;
            }
        }
    }

    // Normal movements
    if (timeOfDay < 0.5)
    {
        birdX += birdSpeed;
        if (birdX > 500) birdX = -60;

        duckX += duckSpeed;
        if(duckX > 440) duckX = 250;

        for(int i=0; i<BABY_DUCK_COUNT; i++)
        {
            babyDuckX[i] += duckSpeed;
            if(babyDuckX[i] > 440) babyDuckX[i] = 250;
        }
    }
    if (timeOfDay < 0.5)
    {
        bx += 0.8;
        if (bx > 250) bx = -500;
    }
    ax += 0.3;
    if (ax > 200) ax = -600;
    glutPostRedisplay();
    glutTimerFunc(20, update, 0);
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    float r, g, b;

    // --- BACKGROUND COLOR LOGIC ---
    if (isRaining)
    {
        // Gloomy grey sky for rain
        r = 0.4;
        g = 0.5;
        b = 0.55;
    }
    else if (timeOfDay < 0.5)
    {
        r = 0.0;
        g = 0.9;
        b = 0.9;
    }
    else
    {
        r = 0.0;
        g = 0.0;
        b = 0.2;
    }

    glClearColor(r, g, b, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw sky objects
    // RAINBOW LOGIC UPDATED: Only shows if rainbow flag is active AND it's day
    if (showRainbow && timeOfDay < 0.5)
    {
        glColor3ub(255, 215, 0);
        sun(25, 30, 175, 450);
        rainbow(250, 300, 150);
    }
    else if (!isRaining && timeOfDay < 0.5)
    {
        glColor3ub(255, 215, 0);
        sun(25, 30, 175, 450);
    }
    else if (!isRaining && timeOfDay >= 0.5)
    {
        drawStars();
        glColor3ub(245, 245, 245);
        sun(25, 30, 175, 450);
    }


    // Ground
    glColor3ub(184, 134, 11);
    glBegin(GL_POLYGON);
    glVertex2d(-40, 300);
    glVertex2d(200, 300);
    glVertex2d(100, 450);
    glEnd();
    glColor3ub(218, 165, 32);
    glBegin(GL_POLYGON);
    glVertex2d(150, 300);
    glVertex2d(350, 300);
    glVertex2d(250, 450);
    glEnd();
    glColor3ub(184, 134, 11);
    glBegin(GL_POLYGON);
    glVertex2d(300, 300);
    glVertex2d(520, 300);
    glVertex2d(400, 450);
    glEnd();

    glColor3ub(0, 255, 0);
    glBegin(GL_POLYGON);
    glVertex2d(0, 0);
    glVertex2d(500, 0);
    glVertex2d(500, 300);
    glVertex2d(0, 300);
    glEnd();

    // River
    glColor3ub(100, 149, 237);
    glBegin(GL_POLYGON);
    glVertex2d(300, 300);
    glVertex2d(250, 150);
    glVertex2d(400, 150);
    glVertex2d(450, 300);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2d(300, 150);
    glVertex2d(250, 0);
    glVertex2d(400, 0);
    glVertex2d(450, 150);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2d(-40, 200);
    glVertex2d(0, 300);
    glVertex2d(500, 300);
    glVertex2d(500, 200);
    glEnd();

    // Clouds logic
    if (isRaining) clouds(100, 100, 100); // Dark clouds
    else if (timeOfDay < 0.5) clouds(255, 255, 255);
    else clouds(80, 90, 110);

    // Boat Logic
    if (timeOfDay < 0.5) boat();
    else
    {
        float originalBx = bx;
        bx = 0;
        boat();
        glLineWidth(2.0);
        glColor3ub(100, 90, 80);
        glBegin(GL_LINES);
        glVertex2f(400, 220);
        glVertex2f(450, 180);
        glEnd();
        glPointSize(5.0);
        glColor3ub(0, 0, 0);
        glBegin(GL_POINTS);
        glVertex2f(450, 180);
        glEnd();
        glLineWidth(1.0);
        bx = originalBx;
    }

    // River banks
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(200, 0);
    glVertex2d(300, 0);
    glVertex2d(200, 150);
    glVertex2d(150, 150);
    glEnd();
    for (int i = 150; i <= 230; i += 15)
    {
        glBegin(GL_POLYGON);
        glVertex2d(i, 160);
        glVertex2d(i + 3, 160);
        glVertex2d(i + 3, 185);
        glVertex2d(i, 185);
        glEnd();
    }
    glBegin(GL_POLYGON);
    glVertex2d(150, 170);
    glVertex2d(230, 170);
    glVertex2d(230, 175);
    glVertex2d(150, 175);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2d(150, 180);
    glVertex2d(230, 180);
    glVertex2d(230, 185);
    glVertex2d(150, 185);
    glEnd();

    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(50, 150);
    glVertex2d(70, 150);
    glVertex2d(70, 300);
    glVertex2d(50, 300);
    glEnd();
    glColor3ub(0, 128, 0);
    sun(30, 40, 35, 320);
    sun(30, 40, 85, 320);
    sun(25, 30, 45, 370);
    sun(30, 30, 70, 370);
    sun(25, 30, 55, 400);

    drawHouse(0,0);
    farmland(0, 0, 150, 60);
    cropsInField(0, 0, 150, 60);
    bambooBridge();

    if (timeOfDay < 0.5)
    {
        sheep(100, 120);
        hen(150, 80); // Using new realistic hen
        farmer(120, 30);
        birds();
        // Using new realistic duck with scaling
        realisticDuck(duckX, 100, 1.5); // Mother duck (larger)
        for(int i=0; i<BABY_DUCK_COUNT; i++)
        {
            realisticDuck(babyDuckX[i], babyDuckY[i], 0.8); // Baby ducks (smaller)
        }
    }

    flower(465, 100);
    flower(475, 100);
    flower(485, 100);
    shearedGrass(465, 100);
    shearedGrass(475, 100);
    shearedGrass(485, 100);
    stone(435, 155, 5, 3);
    stone(440, 165, 7, 4);
    stone(455, 150, 6, 3);
    stone(450, 160, 8, 5);
    stone(445, 170, 5, 3);

    // --- ADDED TREE ON OPPOSITE SIDE (Right bank) ---
    tree(430, 180);

    // --- DRAW RAIN (CALLED LAST TO OVERLAY EVERYTHING) ---
    drawRain();

    glFlush();
    glutSwapBuffers();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Project: Realistic Animals & Rainbow");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(20, update, 0);

    printf("Controls:\n");
    printf("'D' - Day Mode (Triggers rainbow if it was raining)\n");
    printf("'N' - Night Mode\n");
    printf("'R' - Toggle Rain (Stops rain triggers rainbow)\n");
    printf("Spacebar - Toggle Animation\n");

    glutMainLoop();
    return 0;
}
