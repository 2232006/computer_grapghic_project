#define STB_IMAGE_IMPLEMENTATION
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <time.h>
#include <gl/stb_image.h>
#include <gl/glut.h>
//section 1
int windowWidth = 1280, windowHeight = 720;
float carX = 0.0f, gameSpeed = 1.3f, score = 0;
int life = 3;
bool gameOver = false, firstStart = true, isPaused = false;

unsigned int roadID, buildingID, carID, obstacleID;

struct Building {
    float x, y, z;
    float height;
};
std::vector<Building> buildings;  

struct Obstacle {
    float x, y, z;
};
std::vector<Obstacle> obstacles;
// section 2
void drawSubwayObstacle() {
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glTranslatef(-3.2f, 1.5f, 0.0f);
    glScalef(0.6f, 4.0f, 0.6f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(3.2f, 1.5f, 0.0f);
    glScalef(0.6f, 4.0f, 0.6f);
    glutSolidCube(1.0f);
    glPopMatrix();

    for (int i = 0; i < 5; i++) {
        if (i % 2 == 0) glColor3f(1.0f, 0.0f, 0.0f);
        else glColor3f(1.0f, 1.0f, 1.0f);

        glPushMatrix();
        glTranslatef(-2.6f + (i * 1.3f), 3.0f, 0.0f);
        glScalef(1.3f, 0.8f, 0.6f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }

    glColor3f(0.4f, 0.2f, 0.1f);
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 0.0f);
    glScalef(7.0f, 0.5f, 0.8f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glEnable(GL_TEXTURE_2D);
}
//section 3
void resetGameObjects() {
    buildings.clear();
    for (int i = 0; i < 60; i++) {
        float hLeft = 12.0f + (rand() % 25);
        float hRight = 12.0f + (rand() % 25);
        buildings.push_back({ -30.0f, 0.01f, -18.0f * i, hLeft });
        buildings.push_back({ 30.0f, 0.01f, -18.0f * i, hRight });
    }

    obstacles.clear();
    for (int i = 0; i < 7; i++) {
        obstacles.push_back({ (float)(rand() % 24 - 12), 0.0f, -90.0f * (i + 1) });
    }
}
//section 4
void loadTextures() {
    int w, h, ch;
    unsigned char* data;
    stbi_set_flip_vertically_on_load(true);

    const char* files[] = { "road.bmp", "buildings3.bmp", "car.bmp", "obstacle.bmp" };
    unsigned int* ids[] = { &roadID, &buildingID, &carID, &obstacleID };

    for (int i = 0; i < 4; i++) {
        data = stbi_load(files[i], &w, &h, &ch, 0);
        if (data) {
            glGenTextures(1, ids[i]);
            glBindTexture(GL_TEXTURE_2D, *ids[i]);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            stbi_image_free(data);
        }
    }
}
//section 5
void drawCenteredText(std::string text, int y, void* font, float r, float g, float b) {
    glColor3f(r, g, b);
    int textWidth = 0;
    for (char c : text) {
        textWidth += glutBitmapWidth(font, c);
    }
    glRasterPos2i((850 - textWidth) / 2, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}
//section 6
void drawTexturedCube(unsigned int texID, float r, float g, float b) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texID);
    glColor3f(r, g, b);

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(-0.5, -0.5, 0.5);
    glTexCoord2f(1, 0); glVertex3f(0.5, -0.5, 0.5);
    glTexCoord2f(1, 1); glVertex3f(0.5, 0.5, 0.5);
    glTexCoord2f(0, 1); glVertex3f(-0.5, 0.5, 0.5);

    glTexCoord2f(0, 0); glVertex3f(-0.5, -0.5, -0.5);
    glTexCoord2f(1, 0); glVertex3f(0.5, -0.5, -0.5);
    glTexCoord2f(1, 1); glVertex3f(0.5, 0.5, -0.5);
    glTexCoord2f(0, 1); glVertex3f(-0.5, 0.5, -0.5);

    glTexCoord2f(0, 0); glVertex3f(-0.5, 0.5, -0.5);
    glTexCoord2f(1, 0); glVertex3f(0.5, 0.5, -0.5);
    glTexCoord2f(1, 1); glVertex3f(0.5, 0.5, 0.5);
    glTexCoord2f(0, 1); glVertex3f(-0.5, 0.5, 0.5);

    glTexCoord2f(0, 0); glVertex3f(0.5, -0.5, -0.5);
    glTexCoord2f(1, 0); glVertex3f(0.5, 0.5, -0.5);
    glTexCoord2f(1, 1); glVertex3f(0.5, 0.5, 0.5);
    glTexCoord2f(0, 1); glVertex3f(0.5, -0.5, 0.5);

    glTexCoord2f(0, 0); glVertex3f(-0.5, -0.5, -0.5);
    glTexCoord2f(1, 0); glVertex3f(-0.5, 0.5, -0.5);
    glTexCoord2f(1, 1); glVertex3f(-0.5, 0.5, 0.5);
    glTexCoord2f(0, 1); glVertex3f(-0.5, -0.5, 0.5);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

void drawWheel(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(90, 0, 1, 0);
    glColor3f(0.1f, 0.1f, 0.1f);
    glDisable(GL_TEXTURE_2D);
    glutSolidTorus(0.4, 0.9, 10, 20);
    glEnable(GL_TEXTURE_2D);
    glPopMatrix();
}

void drawRealisticCar() {
    glPushMatrix();
    glTranslatef(carX, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(0.0f, 1.2f, 0.0f);
    glScalef(5.5f, 1.5f, 10.0f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    drawTexturedCube(carID, 0.0f, 0.3f, 0.8f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 2.5f, -1.0f);
    glScalef(4.5f, 1.3f, 5.0f);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.2f, 0.2f, 0.22f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glutSolidCube(1.0f);
    glEnable(GL_TEXTURE_2D);
    glPopMatrix();

    drawWheel(-2.6f, 0.8f, 3.5f);
    drawWheel(2.6f, 0.8f, 3.5f);
    drawWheel(-2.6f, 0.8f, -3.5f);
    drawWheel(2.6f, 0.8f, -3.5f);

    glPopMatrix();
}
//section 7
void drawBuildingUnit(float h, float w, float d) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, buildingID);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0, 0); glVertex3f(-w / 2, 0, d / 2);
    glTexCoord2f(1, 0); glVertex3f(w / 2, 0, d / 2);
    glTexCoord2f(1, h / 10); glVertex3f(w / 2, h, d / 2);
    glTexCoord2f(0, h / 10); glVertex3f(-w / 2, h, d / 2);

    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0, 0); glVertex3f(w / 2, 0, -d / 2);
    glTexCoord2f(1, 0); glVertex3f(w / 2, 0, d / 2);
    glTexCoord2f(1, h / 10); glVertex3f(w / 2, h, d / 2);
    glTexCoord2f(0, h / 10); glVertex3f(w / 2, h, -d / 2);

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0, 0); glVertex3f(-w / 2, 0, -d / 2);
    glTexCoord2f(1, 0); glVertex3f(-w / 2, 0, d / 2);
    glTexCoord2f(1, h / 10); glVertex3f(-w / 2, h, d / 2);
    glTexCoord2f(0, h / 10); glVertex3f(-w / 2, h, -d / 2);

    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0, 0); glVertex3f(-w / 2, h, -d / 2);
    glTexCoord2f(1, 0); glVertex3f(w / 2, h, -d / 2);
    glTexCoord2f(1, 1); glVertex3f(w / 2, h, d / 2);
    glTexCoord2f(0, 1); glVertex3f(-w / 2, h, d / 2);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0, 16, 68, 0, 3, -30, 0, 1, 0);

    glColor3f(0.2f, 0.22f, 0.25f);
    glBegin(GL_QUADS);
    glVertex3f(-150, -0.05f, 150);
    glVertex3f(150, -0.05f, 150);
    glVertex3f(150, -0.05f, -6000);
    glVertex3f(-150, -0.05f, -6000);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, roadID);
    glColor3f(1, 1, 1);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0, 0); glVertex3f(-18, 0, 100);
    glTexCoord2f(1, 0); glVertex3f(18, 0, 100);
    glTexCoord2f(1, 800); glVertex3f(18, 0, -8000);
    glTexCoord2f(0, 800); glVertex3f(-18, 0, -8000);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    drawRealisticCar();
    for (auto& b : buildings) {
        glPushMatrix();
        glTranslatef(b.x, b.y, b.z);
        drawBuildingUnit(b.height, 12.0f, 15.0f);
        glPopMatrix();
    }
    for (auto& o : obstacles) {
        glPushMatrix();
        glTranslatef(o.x, o.y, o.z);
        drawSubwayObstacle();
        glPopMatrix();
    }

    // UI Logic
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    if (gameOver) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
        glBegin(GL_QUADS);
        glVertex2i(150, 200); glVertex2i(650, 200);
        glVertex2i(650, 400); glVertex2i(150, 400);
        glEnd();
        glDisable(GL_BLEND);
        drawCenteredText("GAME OVER", 320, GLUT_BITMAP_TIMES_ROMAN_24, 1.0, 0.0, 0.0);
        drawCenteredText("Final Score: " + std::to_string((int)score), 280, GLUT_BITMAP_HELVETICA_18, 1.0, 1.0, 1.0);
        drawCenteredText("Press 'R' to Restart", 240, GLUT_BITMAP_HELVETICA_18, 1.0, 1.0, 0.0);
    }
    else if (firstStart) {
        drawCenteredText("Press SPACE to Start", 300, GLUT_BITMAP_HELVETICA_18, 1.0, 1.0, 0.0);
    }
    else if (isPaused) {
        drawCenteredText("PAUSED", 300, GLUT_BITMAP_TIMES_ROMAN_24, 1.0, 1.0, 0.0);
        drawCenteredText("Click Mouse to Resume", 260, GLUT_BITMAP_HELVETICA_18, 1.0, 1.0, 1.0);
    }
    else {
        std::stringstream ss;
        ss << "Score: " << (int)score << " | Life: " << life;
        std::string info = ss.str();
        glColor3f(1.0f, 0.0f, 0.0f);
        glRasterPos2i(20, 560);
        for (char c : info) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glutSwapBuffers();
}
//section 8
void timer(int v) {
    if (!gameOver && !firstStart && !isPaused) {
        score += 0.15f;
        gameSpeed += 0.00025f;

        for (auto& b : buildings) {
            b.z += gameSpeed;
            if (b.z > 50) b.z = -900;
        }

        float furthestZ = 0;
        for (auto& o : obstacles) if (o.z < furthestZ) furthestZ = o.z;

        for (auto& o : obstacles) {
            o.z += gameSpeed;
            if (o.z > 65) {
                o.z = furthestZ - (80.0f + (rand() % 70));
                o.x = (float)(rand() % 24 - 12);
            }
            if (abs(carX - o.x) < 5.5f && abs(0 - o.z) < 6.0f) {
                life--; o.z = -800;
                if (life <= 0) gameOver = true;
            }
        }
    }
    glutPostRedisplay();
    glutTimerFunc(1000 / 60, timer, 0);
}

void mouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN && !firstStart && !gameOver) {
        isPaused = !isPaused; 
    }
}

void init() {
    glClearColor(0.5f, 0.7f, 0.9f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    loadTextures();
    GLfloat lightPos[] = { 0.0f, 10.0f, 5.0f, 1.0f };

    GLfloat lightAmb[] = { 0.2f, 0.2f, 0.2f, 1.0f }; 
    GLfloat lightDiff[] = { 0.8f, 0.8f, 0.8f, 1.0f }; 
    GLfloat lightSpec[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpec);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    srand(time(NULL));
    resetGameObjects();
}


void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 0.1, 5000.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    if ((key == 32 || key == ' ') && !isPaused) firstStart = false;

    if (tolower(key) == 'r') {
        life = 3; score = 0;
        gameSpeed = 1.3f; carX = 0;
        gameOver = false; firstStart = true; isPaused = false;
        resetGameObjects();
    }

    if (key == 27) exit(0);
}

void specialKeys(int key, int x, int y) {
    if (!gameOver && !firstStart && !isPaused) {
        if (key == GLUT_KEY_LEFT && carX > -14.0) carX -= 2.0f;
        if (key == GLUT_KEY_RIGHT && carX < 14.0) carX += 2.0f;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Car Driving Game");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);

    glutMouseFunc(mouse);

    glutMainLoop();
    return 0;
}