#include <GL/glut.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include<math.h>

using namespace std;

// ---------------------- Game States ----------------------
enum GameState { START, PLAYING, GAMEOVER };
GameState state = START;

// ---------------------- Game Variables ----------------------
float birdY = 0.0f;
float velocity = 0.0f;
float gravity = -0.002f;
int score = 0;

// Pipe variables
float pipeX = 0.6f;
float gapY;
float pipeSpeed = 0.003f;
float gapSize = 0.6f;

// ---------------------- Extra Variables ----------------------
bool pipesMove = false;
float pipeMoveOffset = 0.0f;
float pipeMoveSpeed = 0.002f;
int pipesPassed = 0;

// Lives
int lives = 3;

// Power-up
bool powerUpActive = false;
float powerUpX = 0.0f;
float powerUpY = 0.0f;

// ---------------------- Reset Function ----------------------
void resetGame() {
    birdY = 0.0f;
    velocity = 0.0f;
    pipeX = 0.6f;
    pipeSpeed = 0.003f;
    score = 0;
    pipesPassed = 0;
    pipesMove = false;
    pipeMoveOffset = 0.0f;
    pipeMoveSpeed = 0.002f;
    lives = 3;
    powerUpActive = false;
    gapY = ((rand() % 100) / 100.0f) - 0.5f;
    state = PLAYING;
}

// ---------------------- Draw Bird ----------------------
void drawBird() {
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(-0.1f, birdY - 0.05f);
        glVertex2f(-0.05f, birdY - 0.05f);
        glVertex2f(-0.05f, birdY + 0.05f);
        glVertex2f(-0.1f, birdY + 0.05f);
    glEnd();
}

// ---------------------- Draw Pipe ----------------------
void drawPipe(float x, float gapY) {
    glColor3f(0.0f, 0.8f, 0.0f);

    // Upper pipe
    glBegin(GL_QUADS);
        glVertex2f(x, 1.0f);
        glVertex2f(x + 0.1f, 1.0f);
        glVertex2f(x + 0.1f, gapY + gapSize/2);
        glVertex2f(x, gapY + gapSize/2);
    glEnd();

    // Lower pipe
    glBegin(GL_QUADS);
        glVertex2f(x, -1.0f);
        glVertex2f(x + 0.1f, -1.0f);
        glVertex2f(x + 0.1f, gapY - gapSize/2);
        glVertex2f(x, gapY - gapSize/2);
    glEnd();
}

// ---------------------- Draw Power-Up ----------------------
void drawPowerUp() {
    if (powerUpActive) {
        glColor3f(1.0f, 0.0f, 1.0f); // magenta star
        glBegin(GL_POLYGON);
        for (int i = 0; i < 360; i += 45) {
            float rad = i * 3.1416 / 180;
            float r = (i % 90 == 0) ? 0.03f : 0.015f; // star shape
            float x = powerUpX + r * cos(rad);
            float y = powerUpY + r * sin(rad);
            glVertex2f(x, y);
        }
        glEnd();
    }
}

// ---------------------- Draw Text ----------------------
void drawText(const char* str, float x, float y, float r, float g, float b) {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    while (*str) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *str);
        str++;
    }
}

// ---------------------- Draw Start Screen ----------------------
void drawStartScreen() {
    drawText("FLAPPY BIRD", -0.25f, 0.4f, 1, 0, 0);

    // Play Button
    glColor3f(0.2f, 0.7f, 1.0f);
    glBegin(GL_QUADS);
        glVertex2f(-0.2f, -0.1f);
        glVertex2f( 0.2f, -0.1f);
        glVertex2f( 0.2f,  0.1f);
        glVertex2f(-0.2f,  0.1f);
    glEnd();

    drawText("PLAY", -0.05f, 0.0f, 1, 1, 1);
}

// ---------------------- Display Function ----------------------
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (state == START) {
        drawStartScreen();
    } else if (state == PLAYING) {
        drawBird();
        float currentGapY = gapY + (pipesMove ? pipeMoveOffset : 0.0f);
        drawPipe(pipeX, currentGapY);

        // Draw power-up if active
        drawPowerUp();

        // Show score
        char buffer[30];
        sprintf(buffer, "Score: %d", score);
        drawText(buffer, -0.95f, 0.9f, 0, 0, 0);

        // Show lives
        char lifeBuf[30];
        sprintf(lifeBuf, "Lives: %d", lives);
        drawText(lifeBuf, 0.7f, 0.9f, 1, 0, 0);
    } else if (state == GAMEOVER) {
        drawText("GAME OVER!", -0.2f, 0.2f, 1, 0, 0);
        drawText("Press R to Restart", -0.3f, 0.0f, 1, 1, 1);

        char buffer[30];
        sprintf(buffer, "Final Score: %d", score);
        drawText(buffer, -0.2f, -0.2f, 1, 1, 0);
    }

    glutSwapBuffers();
}

// ---------------------- Update Function ----------------------
void update(int value) {
    if (state == PLAYING) {
        // Bird physics
        velocity += gravity;
        birdY += velocity;

        // Pipe movement
        pipeX -= pipeSpeed;

        // When pipe goes off screen, reset
        if (pipeX < -1.0f) {
            pipeX = 1.0f;
            gapY = ((rand() % 100) / 100.0f) - 0.5f;
            score++;
            pipesPassed++;

            // 30% chance to spawn power-up inside gap
            if (rand() % 100 < 30) {
                powerUpActive = true;
                powerUpX = pipeX + 0.05f;
                powerUpY = gapY;
            }

            if (pipesPassed >= 3) {
                pipesMove = true;
            }
            if (score % 5 == 0) pipeSpeed += 0.001f;
        }

        // If pipes should move, update offset
        if (pipesMove) {
            pipeMoveOffset += pipeMoveSpeed;
            if (pipeMoveOffset > 0.2f || pipeMoveOffset < -0.2f) {
                pipeMoveSpeed = -pipeMoveSpeed;
            }
        }

        // Collision detection
        float currentGapY = gapY + (pipesMove ? pipeMoveOffset : 0.0f);
        bool hitPipe = false;

        if (birdY - 0.05f < currentGapY - gapSize/2 || birdY + 0.05f > currentGapY + gapSize/2) {
            if (pipeX < -0.05f && pipeX + 0.1f > -0.1f) {
                hitPipe = true;
            }
        }
        if (birdY < -1.0f || birdY > 1.0f) {
            hitPipe = true;
        }

        if (hitPipe) {
            lives--;
            if (lives <= 0) {
                state = GAMEOVER;
                cout << "Game Over! Final Score: " << score << endl;
            } else {
                // Reset bird position instead of ending game
                birdY = 0.0f;
                velocity = 0.0f;
                pipeX = 0.6f;
            }
        }

        // Power-up collection
        if (powerUpActive && fabs(powerUpX + 0.05f - (-0.075f)) < 0.1f && fabs(birdY - powerUpY) < 0.1f) {
            lives++;
            powerUpActive = false;
        }

        // Move power-up with pipe
        if (powerUpActive) {
            powerUpX -= pipeSpeed;
            if (powerUpX < -1.0f) powerUpActive = false;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// ---------------------- Keyboard Input ----------------------
void keyboard(unsigned char key, int x, int y) {
    if (state == PLAYING && key == 32) {
        velocity = 0.04f;
    }
    if (state == GAMEOVER && (key == 'r' || key == 'R')) {
        resetGame();
    }
    if (key == 27) exit(0);
}

// ---------------------- Mouse Input ----------------------
void mouse(int button, int action, int x, int y) {
    if (state == START && button == GLUT_LEFT_BUTTON && action == GLUT_DOWN) {
        int windowWidth = glutGet(GLUT_WINDOW_WIDTH);
        int windowHeight = glutGet(GLUT_WINDOW_HEIGHT);
        float normX = (float)x / windowWidth * 2 - 1;
        float normY = 1 - (float)y / windowHeight * 2;

        if (normX >= -0.2f && normX <= 0.2f && normY >= -0.1f && normY <= 0.1f) {
            resetGame();
        }
    }
}

// ---------------------- Main ----------------------
int main(int argc, char** argv) {
    srand(time(0));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Flappy Bird - OpenGL");

    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);
    gluOrtho2D(-1, 1, -1, 1);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}
