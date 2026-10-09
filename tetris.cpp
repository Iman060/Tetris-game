#include <GL/freeglut.h>
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstring>

using namespace std;

// Board configuration
const int WIDTH = 12;
const int HEIGHT = 20;
const int BLOCK_SIZE = 30;

// Game states
bool inMenu = true;
bool inHowToPlay = false;
bool isPaused = false;
bool gameOver = false;

// Statistics
int grid[HEIGHT][WIDTH] = {0};
int score = 0;
int linesCleared = 0;
int startTime = 0;
int elapsedTime = 0;
int lastFallTime = 0;
int fallInterval = 500; // ms per drop

// Block structure
struct Block {
    int shape[4][4];
    int size;
    int color;
};

struct ActiveBlock {
    Block block;
    int x, y;
} current;

// All 7 standard Tetris tetrominoes
const int TOTAL_BLOCKS = 7;
Block blocks[TOTAL_BLOCKS] = {
    // 1: O-Block (Yellow)
    {{{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, 2, 1},
    // 2: I-Block (Cyan)
    {{{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}}, 4, 2},
    // 3: T-Block (Purple)
    {{{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, 3, 3},
    // 4: S-Block (Green)
    {{{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, 3, 4},
    // 5: Z-Block (Red)
    {{{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}, 3, 5},
    // 6: J-Block (Blue)
    {{{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, 3, 6},
    // 7: L-Block (Orange)
    {{{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, 3, 7}
};

// RGB Color palette for blocks (1 to 7)
const float COLORS[8][3] = {
    {0.08f, 0.10f, 0.15f}, // 0: Background
    {0.95f, 0.85f, 0.10f}, // 1: Yellow (O)
    {0.00f, 0.85f, 0.95f}, // 2: Cyan (I)
    {0.70f, 0.20f, 0.90f}, // 3: Purple (T)
    {0.20f, 0.85f, 0.30f}, // 4: Green (S)
    {0.95f, 0.25f, 0.25f}, // 5: Red (Z)
    {0.15f, 0.45f, 0.95f}, // 6: Blue (J)
    {1.00f, 0.55f, 0.10f}  // 7: Orange (L)
};

// Function prototypes
void resetGame();
void spawnBlock();
bool canPlace(int shape[4][4], int x, int y, int size);
bool canMove(int dx, int dy);
void placeBlock();
void clearLines();
void rotateBlock();
int getGhostY();

// Draw a single cell with borders and bevel highlight
void drawCell(int x, int y, int color, bool isGhost = false) {
    float r = COLORS[color][0];
    float g = COLORS[color][1];
    float b = COLORS[color][2];

    float px = x * BLOCK_SIZE;
    float py = y * BLOCK_SIZE;

    if (isGhost) {
        // Ghost piece outline
        glColor3f(r * 0.6f, g * 0.6f, b * 0.6f);
        glLineWidth(2.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(px + 2, py + 2);
        glVertex2f(px + BLOCK_SIZE - 2, py + 2);
        glVertex2f(px + BLOCK_SIZE - 2, py + BLOCK_SIZE - 2);
        glVertex2f(px + 2, py + BLOCK_SIZE - 2);
        glEnd();
        return;
    }

    // Main cell body
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(px, py);
    glVertex2f(px + BLOCK_SIZE, py);
    glVertex2f(px + BLOCK_SIZE, py + BLOCK_SIZE);
    glVertex2f(px, py + BLOCK_SIZE);
    glEnd();

    // Top & Left highlight
    glColor3f(min(1.0f, r * 1.35f), min(1.0f, g * 1.35f), min(1.0f, b * 1.35f));
    glBegin(GL_POLYGON);
    glVertex2f(px, py);
    glVertex2f(px + BLOCK_SIZE, py);
    glVertex2f(px + BLOCK_SIZE - 3, py + 3);
    glVertex2f(px + 3, py + 3);
    glVertex2f(px + 3, py + BLOCK_SIZE - 3);
    glVertex2f(px, py + BLOCK_SIZE);
    glEnd();

    // Bottom & Right shadow
    glColor3f(r * 0.6f, g * 0.6f, b * 0.6f);
    glBegin(GL_POLYGON);
    glVertex2f(px + BLOCK_SIZE, py);
    glVertex2f(px + BLOCK_SIZE, py + BLOCK_SIZE);
    glVertex2f(px, py + BLOCK_SIZE);
    glVertex2f(px + 3, py + BLOCK_SIZE - 3);
    glVertex2f(px + BLOCK_SIZE - 3, py + BLOCK_SIZE - 3);
    glVertex2f(px + BLOCK_SIZE - 3, py + 3);
    glEnd();

    // Dark outline
    glColor3f(0.05f, 0.06f, 0.10f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(px, py);
    glVertex2f(px + BLOCK_SIZE, py);
    glVertex2f(px + BLOCK_SIZE, py + BLOCK_SIZE);
    glVertex2f(px, py + BLOCK_SIZE);
    glEnd();
}

// Draw text on screen
void drawText(float x, float y, const string& text, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

// Draw the grid and game board
void drawGrid() {
    // Subtle grid lines
    glColor3f(0.12f, 0.15f, 0.22f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (int x = 0; x <= WIDTH; ++x) {
        glVertex2f(x * BLOCK_SIZE, 0);
        glVertex2f(x * BLOCK_SIZE, HEIGHT * BLOCK_SIZE);
    }
    for (int y = 0; y <= HEIGHT; ++y) {
        glVertex2f(0, y * BLOCK_SIZE);
        glVertex2f(WIDTH * BLOCK_SIZE, y * BLOCK_SIZE);
    }
    glEnd();

    // Draw placed blocks
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (grid[y][x]) {
                drawCell(x, y, grid[y][x]);
            }
        }
    }

    // Draw ghost piece preview
    int gy = getGhostY();
    if (gy != current.y) {
        for (int i = 0; i < current.block.size; ++i) {
            for (int j = 0; j < current.block.size; ++j) {
                if (current.block.shape[i][j]) {
                    drawCell(current.x + j, gy + i, current.block.color, true);
                }
            }
        }
    }

    // Draw active falling block
    for (int i = 0; i < current.block.size; ++i) {
        for (int j = 0; j < current.block.size; ++j) {
            if (current.block.shape[i][j]) {
                drawCell(current.x + j, current.y + i, current.block.color);
            }
        }
    }

    // Header HUD banner
    glColor4f(0.05f, 0.06f, 0.10f, 0.85f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(WIDTH * BLOCK_SIZE, 0);
    glVertex2f(WIDTH * BLOCK_SIZE, 50);
    glVertex2f(0, 50);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(15, 30, "Score: " + to_string(score));
    drawText(WIDTH * BLOCK_SIZE - 110, 30, "Time: " + to_string(elapsedTime / 1000) + "s");

    // Pause overlay
    if (isPaused) {
        glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
        glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(WIDTH * BLOCK_SIZE, 0);
        glVertex2f(WIDTH * BLOCK_SIZE, HEIGHT * BLOCK_SIZE);
        glVertex2f(0, HEIGHT * BLOCK_SIZE);
        glEnd();

        glColor3f(1.0f, 0.85f, 0.2f);
        drawText(WIDTH * BLOCK_SIZE / 2 - 40, HEIGHT * BLOCK_SIZE / 2 - 20, "PAUSED");
        glColor3f(0.8f, 0.8f, 0.9f);
        drawText(WIDTH * BLOCK_SIZE / 2 - 75, HEIGHT * BLOCK_SIZE / 2 + 15, "Press 'P' to Resume", GLUT_BITMAP_HELVETICA_12);
    }

    // Game Over overlay
    if (gameOver) {
        glColor4f(0.05f, 0.05f, 0.08f, 0.85f);
        glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(WIDTH * BLOCK_SIZE, 0);
        glVertex2f(WIDTH * BLOCK_SIZE, HEIGHT * BLOCK_SIZE);
        glVertex2f(0, HEIGHT * BLOCK_SIZE);
        glEnd();

        glColor3f(1.0f, 0.3f, 0.3f);
        drawText(WIDTH * BLOCK_SIZE / 2 - 60, HEIGHT * BLOCK_SIZE / 2 - 40, "GAME OVER");
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(WIDTH * BLOCK_SIZE / 2 - 50, HEIGHT * BLOCK_SIZE / 2 - 10, "Score: " + to_string(score));
        glColor3f(1.0f, 0.85f, 0.2f);
        drawText(WIDTH * BLOCK_SIZE / 2 - 80, HEIGHT * BLOCK_SIZE / 2 + 30, "Press 'R' to Restart");
        glColor3f(0.8f, 0.8f, 0.9f);
        drawText(WIDTH * BLOCK_SIZE / 2 - 80, HEIGHT * BLOCK_SIZE / 2 + 60, "Press 'M' for Menu", GLUT_BITMAP_HELVETICA_12);
    }
}

// Check if block position is valid
bool canPlace(int shape[4][4], int x, int y, int size) {
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (shape[i][j]) {
                int nx = x + j;
                int ny = y + i;
                if (nx < 0 || nx >= WIDTH || ny >= HEIGHT || (ny >= 0 && grid[ny][nx])) {
                    return false;
                }
            }
        }
    }
    return true;
}

// Check movement validity
bool canMove(int dx, int dy) {
    return canPlace(current.block.shape, current.x + dx, current.y + dy, current.block.size);
}

// Calculate ghost piece Y coordinate
int getGhostY() {
    int gy = current.y;
    while (canPlace(current.block.shape, current.x, gy + 1, current.block.size)) {
        gy++;
    }
    return gy;
}

// Rotate block clockwise with wall kick check
void rotateBlock() {
    int temp[4][4] = {0};
    int s = current.block.size;
    for (int i = 0; i < s; ++i) {
        for (int j = 0; j < s; ++j) {
            temp[j][s - 1 - i] = current.block.shape[i][j];
        }
    }

    if (canPlace(temp, current.x, current.y, s)) {
        memcpy(current.block.shape, temp, sizeof(temp));
    } else if (canPlace(temp, current.x - 1, current.y, s)) {
        current.x -= 1;
        memcpy(current.block.shape, temp, sizeof(temp));
    } else if (canPlace(temp, current.x + 1, current.y, s)) {
        current.x += 1;
        memcpy(current.block.shape, temp, sizeof(temp));
    }
}

// Place block permanently into grid
void placeBlock() {
    for (int i = 0; i < current.block.size; ++i) {
        for (int j = 0; j < current.block.size; ++j) {
            if (current.block.shape[i][j]) {
                int bx = current.x + j;
                int by = current.y + i;
                if (by >= 0 && by < HEIGHT && bx >= 0 && bx < WIDTH) {
                    grid[by][bx] = current.block.color;
                }
            }
        }
    }
}

// Clear full horizontal rows and update score
void clearLines() {
    int cleared = 0;
    for (int y = HEIGHT - 1; y >= 0; --y) {
        bool full = true;
        for (int x = 0; x < WIDTH; ++x) {
            if (grid[y][x] == 0) {
                full = false;
                break;
            }
        }

        if (full) {
            cleared++;
            for (int row = y; row > 0; --row) {
                memcpy(grid[row], grid[row - 1], sizeof(grid[row]));
            }
            memset(grid[0], 0, sizeof(grid[0]));
            y++; // Re-check current row
        }
    }

    if (cleared > 0) {
        linesCleared += cleared;
        int pts[5] = {0, 100, 300, 500, 800};
        score += (cleared <= 4 ? pts[cleared] : 1000);
        // Speed up gradually
        fallInterval = max(120, 500 - (linesCleared / 5) * 40);
    }
}

// Spawn a new random tetromino
void spawnBlock() {
    current.block = blocks[rand() % TOTAL_BLOCKS];
    current.x = (WIDTH - current.block.size) / 2;
    current.y = 0;

    if (!canPlace(current.block.shape, current.x, current.y, current.block.size)) {
        gameOver = true;
    }
}

// Reset game variables
void resetGame() {
    memset(grid, 0, sizeof(grid));
    gameOver = false;
    isPaused = false;
    score = 0;
    linesCleared = 0;
    fallInterval = 500;
    startTime = glutGet(GLUT_ELAPSED_TIME);
    lastFallTime = startTime;
    spawnBlock();
}

// Draw Main Menu Screen
void drawMenu() {
    glColor3f(0.0f, 0.85f, 0.95f);
    drawText(WIDTH * BLOCK_SIZE / 2 - 50, 160, "T E T R I S");

    glColor3f(0.7f, 0.8f, 0.95f);
    drawText(WIDTH * BLOCK_SIZE / 2 - 80, 200, "Classic Arcade C++", GLUT_BITMAP_HELVETICA_12);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(WIDTH * BLOCK_SIZE / 2 - 65, 270, "1. New Game");
    drawText(WIDTH * BLOCK_SIZE / 2 - 65, 315, "2. How to Play");
    drawText(WIDTH * BLOCK_SIZE / 2 - 65, 360, "ESC. Exit");

    glColor3f(0.5f, 0.6f, 0.7f);
    drawText(WIDTH * BLOCK_SIZE / 2 - 85, 430, "Press 1 or 2 to start", GLUT_BITMAP_HELVETICA_12);
}

// Draw How To Play Screen
void drawHowToPlay() {
    glColor3f(0.0f, 0.85f, 0.95f);
    drawText(WIDTH * BLOCK_SIZE / 2 - 65, 120, "HOW TO PLAY");

    glColor3f(0.9f, 0.95f, 1.0f);
    drawText(40, 180, "Left / Right : Move Block");
    drawText(40, 220, "Up Arrow     : Rotate");
    drawText(40, 260, "Down Arrow   : Soft Drop");
    drawText(40, 300, "Spacebar     : Hard Drop");
    drawText(40, 340, "P            : Pause / Resume");
    drawText(40, 380, "R            : Restart Game");
    drawText(40, 420, "M            : Main Menu");

    glColor3f(1.0f, 0.85f, 0.2f);
    drawText(40, 480, "Clear rows to earn points!", GLUT_BITMAP_HELVETICA_12);

    glColor3f(0.6f, 0.7f, 0.8f);
    drawText(40, 520, "Press 'M' or '1' to return", GLUT_BITMAP_HELVETICA_12);
}

// Main GLUT display callback
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (inMenu) {
        drawMenu();
    } else if (inHowToPlay) {
        drawHowToPlay();
    } else {
        drawGrid();
    }

    glutSwapBuffers();
}

// Main game timer loop (~60 FPS)
void gameLoop(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);

    if (!gameOver && !isPaused && !inMenu && !inHowToPlay) {
        elapsedTime = now - startTime;

        if (now - lastFallTime > fallInterval) {
            if (canMove(0, 1)) {
                current.y++;
            } else {
                placeBlock();
                clearLines();
                spawnBlock();
            }
            lastFallTime = now;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, gameLoop, 0);
}

// Special keyboard keys (Arrows)
void special(int key, int, int) {
    if (inMenu || inHowToPlay || gameOver || isPaused) return;

    if (key == GLUT_KEY_LEFT && canMove(-1, 0)) {
        current.x--;
    } else if (key == GLUT_KEY_RIGHT && canMove(1, 0)) {
        current.x++;
    } else if (key == GLUT_KEY_DOWN && canMove(0, 1)) {
        current.y++;
        score += 1;
        lastFallTime = glutGet(GLUT_ELAPSED_TIME);
    } else if (key == GLUT_KEY_UP) {
        rotateBlock();
    }
}

// Standard keyboard keys
void keyboard(unsigned char key, int, int) {
    switch (key) {
        case 27: // ESC
            exit(0);
            break;

        case ' ': // Spacebar: Hard Drop or Rotate
            if (!inMenu && !inHowToPlay && !gameOver && !isPaused) {
                int gy = getGhostY();
                score += (gy - current.y) * 2;
                current.y = gy;
                placeBlock();
                clearLines();
                spawnBlock();
                lastFallTime = glutGet(GLUT_ELAPSED_TIME);
            }
            break;

        case 'p':
        case 'P':
            if (!inMenu && !inHowToPlay && !gameOver) {
                isPaused = !isPaused;
            }
            break;

        case 'r':
        case 'R':
            inMenu = false;
            inHowToPlay = false;
            resetGame();
            break;

        case '1':
            inMenu = false;
            inHowToPlay = false;
            resetGame();
            break;

        case '2':
            if (inMenu) {
                inMenu = false;
                inHowToPlay = true;
            }
            break;

        case 'm':
        case 'M':
            inMenu = true;
            inHowToPlay = false;
            break;
    }
}

// Initialize OpenGL and game setup
void init() {
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, WIDTH * BLOCK_SIZE, HEIGHT * BLOCK_SIZE, 0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Enable Alpha Blending
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    srand(static_cast<unsigned int>(time(0)));
    startTime = glutGet(GLUT_ELAPSED_TIME);
}

// Application entry point
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH * BLOCK_SIZE, HEIGHT * BLOCK_SIZE);
    glutInitWindowPosition(300, 100);
    glutCreateWindow("Tetris - Arcade Edition");

    init();

    glutDisplayFunc(display);
    glutSpecialFunc(special);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, gameLoop, 0);

    glutMainLoop();
    return 0;
}
