#include <GL/freeglut.h>
#include <bits/stdc++.h>

using namespace std;

const int WIDTH = 12;
const int HEIGHT = 20;
const int BLOCK_SIZE = 30;

int grid[HEIGHT][WIDTH] = {0};
bool gameOver = false;
bool isPaused = false;
bool inMenu = true;
bool inHowToPlay = false;
int score = 0;
int startTime = 0;
int elapsedTime = 0;

struct Block {
    int shape[4][4];
    int size;
    int color;
};

struct ActiveBlock {
    Block block;
    int x, y;
} current;

Block blocks[5] = {
    {{{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, 2, 1}, // O
    {{{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}}, 4, 2}, // I
    {{{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, 3, 3}, // T
    {{{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, 3, 4}, // S
    {{{1,0,0,0},{1,0,0,0},{1,1,0,0},{0,0,0,0}}, 3, 5}  // L
};

void drawCell(int x, int y, int color) {
    glColor3f((color * 40 % 255) / 255.0f, (color * 80 % 255) / 255.0f, (color * 120 % 255) / 255.0f);
    glBegin(GL_QUADS);
    glVertex2f(x * BLOCK_SIZE, y * BLOCK_SIZE);
    glVertex2f((x + 1) * BLOCK_SIZE, y * BLOCK_SIZE);
    glVertex2f((x + 1) * BLOCK_SIZE, (y + 1) * BLOCK_SIZE);
    glVertex2f(x * BLOCK_SIZE, (y + 1) * BLOCK_SIZE);
    glEnd();
}

void drawText(float x, float y, const string& text) {
    glRasterPos2f(x, y);
    for (char c : text)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawGrid() {
    for (int y = 0; y < HEIGHT; ++y)
        for (int x = 0; x < WIDTH; ++x)
            if (grid[y][x]) drawCell(x, y, grid[y][x]);

    for (int i = 0; i < current.block.size; ++i)
        for (int j = 0; j < current.block.size; ++j)
            if (current.block.shape[i][j])
                drawCell(current.x + j, current.y + i, current.block.color);

    drawText(10, 20, "Score: " + to_string(score));
    drawText(10, 40, "Time: " + to_string(elapsedTime / 1000) + "s");

    if (isPaused)
        drawText(WIDTH * BLOCK_SIZE / 2 - 30, 100, "PAUSED");

    if (gameOver)
        drawText(WIDTH * BLOCK_SIZE / 2 - 90, 140, "GAME OVER - Press R");
}

bool canPlace(int shape[4][4], int x, int y, int size) {
    for (int i = 0; i < size; ++i)
        for (int j = 0; j < size; ++j)
            if (shape[i][j]) {
                int nx = x + j, ny = y + i;
                if (nx < 0 || nx >= WIDTH || ny >= HEIGHT || (ny >= 0 && grid[ny][nx]))
                    return false;
            }
    return true;
}

void rotateBlock() {
    int temp[4][4] = {0};
    for (int i = 0; i < current.block.size; ++i)
        for (int j = 0; j < current.block.size; ++j)
            temp[j][current.block.size - 1 - i] = current.block.shape[i][j];

    if (canPlace(temp, current.x, current.y, current.block.size))
        memcpy(current.block.shape, temp, sizeof(temp));
}

bool canMove(int dx, int dy) {
    return canPlace(current.block.shape, current.x + dx, current.y + dy, current.block.size);
}

void placeBlock() {
    for (int i = 0; i < current.block.size; ++i)
        for (int j = 0; j < current.block.size; ++j)
            if (current.block.shape[i][j])
                grid[current.y + i][current.x + j] = current.block.color;
}

void clearLines() {
    for (int y = HEIGHT - 1; y >= 0; --y) {
        bool full = true;
        for (int x = 0; x < WIDTH; ++x)
            if (grid[y][x] == 0) full = false;

        if (full) {
            for (int row = y; row > 0; --row)
                memcpy(grid[row], grid[row - 1], sizeof(grid[row]));
            memset(grid[0], 0, sizeof(grid[0]));
            score += 10;
            y++; 
        }
    }
}

void spawnBlock() {
    current.block = blocks[rand() % 5];
    current.x = rand() % (WIDTH - current.block.size + 1);
    current.y = 0;
    if (!canPlace(current.block.shape, current.x, current.y, current.block.size))
        gameOver = true;
}

void resetGame() {
    memset(grid, 0, sizeof(grid));
    gameOver = false;
    isPaused = false;
    score = 0;
    startTime = glutGet(GLUT_ELAPSED_TIME);
    spawnBlock();
}

void drawMenu() {
    drawText(WIDTH * BLOCK_SIZE / 2 - 70, 120, "1. New Game");
    drawText(WIDTH * BLOCK_SIZE / 2 - 70, 160, "2. How to Play");
}

void drawHowToPlay() {
    drawText(50, 100, "? ? ?: Move Block");
    drawText(50, 130, "Space: Rotate");
    drawText(50, 160, "P: Pause");
    drawText(50, 190, "R: Restart");
    drawText(50, 220, "M: Menu");
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    if (inMenu)
        drawMenu();
    else if (inHowToPlay)
        drawHowToPlay();
    else
        drawGrid();
    glutSwapBuffers();
}

void gameLoop(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    if (!gameOver && !isPaused && !inMenu && !inHowToPlay) {
        elapsedTime = now - startTime;
        static int lastFall = 0;
        if (now - lastFall > 500) {
            if (canMove(0, 1)) current.y++;
            else {
                placeBlock();
                clearLines();
                spawnBlock();
            }
            lastFall = now;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, gameLoop, 0);
}

void special(int key, int, int) {
    if (inMenu || inHowToPlay || gameOver || isPaused) return;
    if (key == GLUT_KEY_LEFT && canMove(-1, 0)) current.x--;
    else if (key == GLUT_KEY_RIGHT && canMove(1, 0)) current.x++;
    else if (key == GLUT_KEY_DOWN && canMove(0, 1)) current.y++;
}

void keyboard(unsigned char key, int, int) {
    switch (key) {
        case ' ': if (!inMenu && !inHowToPlay && !gameOver && !isPaused) rotateBlock(); break;
        case 'p': case 'P': if (!inMenu && !inHowToPlay) isPaused = !isPaused; break;
        case 'r': case 'R': inMenu = false; inHowToPlay = false; gameOver = false; isPaused = false; resetGame(); break;
        case '1': inMenu = false; resetGame(); break;
        case '2': inMenu = false; inHowToPlay = true; break;
        case 'm': case 'M': inMenu = true; inHowToPlay = false; break;
    }
}

void init() {
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, WIDTH * BLOCK_SIZE, HEIGHT * BLOCK_SIZE, 0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    srand(static_cast<unsigned>(time(0)));
    startTime = glutGet(GLUT_ELAPSED_TIME);
    spawnBlock();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH * BLOCK_SIZE, HEIGHT * BLOCK_SIZE);
    glutCreateWindow("Tetris - 5 Blocks");
    init();
    glutDisplayFunc(display);
    glutSpecialFunc(special);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, gameLoop, 0);
    glutMainLoop();
    return 0;
}