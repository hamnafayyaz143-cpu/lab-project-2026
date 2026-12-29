#include "util.h"

const int windowWidth = 1080;    // Width of the game window.
const int windowHeight = 860;    // Height of the game window.
const int birdWidth = 48;        // Bird image width and collision width.
const int birdHeight = 39;       // Bird image height and collision height.
const int pillarWidth = 70;      // Width of each pillar's main part.
const int pillarCapWidth = 86;   // Wider rectangles at the pillar openings.
const int pillarCapHeight = 18;  // Height of each pillar cap.
const int gap = 190;             // Empty space the bird flies through.
const int pillarCount = 3;

int px[pillarCount];             // Left edge of each pillar.
int gapY[pillarCount];           // Bottom edge of each pillar opening.
bool passed[pillarCount];        // Stops a pillar scoring more than once.
int birdx = 250;                 // Bird's left-right position.
float birdy = 430;               // Bird's bottom position.
float birdVelocity = 0;          // Positive moves up; negative moves down.
int score = 0;                   // Points earned by passing pillars.
int lives = 3;                   // Attempts remaining.
bool gameOver = false;           // Stops movement after the last life.

void SetCanvasSize(int width, int height)
{
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, windowWidth, 0, windowHeight, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
///  logic start from here 
void restart()
{
    birdx = 250;
    birdy = 430;
    birdVelocity = 0;

    for (int i = 0; i < pillarCount; i++)
    {
        px[i] = 650 + i * 350;
        gapY[i] = GetRandInRange(150, 500);
        passed[i] = false;
    }
}

void drawPillar()
{
    for (int i = 0; i < pillarCount; i++)
    {
        int capX = px[i] - (pillarCapWidth - pillarWidth) / 2;
        int bottomCapY = gapY[i] - pillarCapHeight;
        int topCapY = gapY[i] + gap;

        DrawRectangle(px[i], 0, pillarWidth, bottomCapY, colors[GREEN]);
        DrawRectangle(capX, bottomCapY, pillarCapWidth,
                      pillarCapHeight, colors[GREEN]);
        DrawRectangle(capX, topCapY, pillarCapWidth,
                      pillarCapHeight, colors[GREEN]);
        DrawRectangle(px[i], topCapY + pillarCapHeight, pillarWidth,
                      windowHeight - topCapY - pillarCapHeight, colors[GREEN]);
    }
}

bool birdHitsRectangle(int x, int y, int width, int height)
{
    return birdx < x + width &&
           birdx + birdWidth > x &&
           birdy < y + height &&
           birdy + birdHeight > y;
}

bool collision()
{
    if (birdy <= 0 || birdy + birdHeight >= windowHeight)
    {
        return true;
    }

    for (int i = 0; i < pillarCount; i++)
    {
        int capX = px[i] - (pillarCapWidth - pillarWidth) / 2;
        int bottomCapY = gapY[i] - pillarCapHeight;
        int topCapY = gapY[i] + gap;

        if (birdHitsRectangle(px[i], 0, pillarWidth, bottomCapY) ||
            birdHitsRectangle(capX, bottomCapY,
                              pillarCapWidth, pillarCapHeight) ||
            birdHitsRectangle(capX, topCapY,
                              pillarCapWidth, pillarCapHeight) ||
            birdHitsRectangle(px[i], topCapY + pillarCapHeight,
                              pillarWidth,
                              windowHeight - topCapY - pillarCapHeight))
        {
            return true;
        }
    }

    return false;
}

void movePillar()
{
    for (int i = 0; i < pillarCount; i++)
    {
        px[i] -= 3;

        if (!passed[i] &&
            px[i] + pillarWidth + (pillarCapWidth - pillarWidth) / 2 < birdx)
        {
            score += 10;
            passed[i] = true;
        }

        if (px[i] + pillarWidth +
                (pillarCapWidth - pillarWidth) / 2 < 0)
        {
            int rightmost = px[0];
            for (int j = 1; j < pillarCount; j++)
            {
                if (px[j] > rightmost)
                {
                    rightmost = px[j];
                }
            }

            px[i] = rightmost + 350;
            gapY[i] = GetRandInRange(150, 500);
            passed[i] = false;
        }
    }
}



void moveBird()
{
    birdVelocity -= 0.28f;
    if (birdVelocity < -7.0f)
    {
        birdVelocity = -7.0f;
    }
    birdy += birdVelocity;
}

void GameDisplay()
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1, 1, 1);
    DrawImageFile("1.jpeg", 0, 0, windowWidth, windowHeight);
    drawPillar();
    DrawImageFile("bird.png", birdx, birdy, birdWidth, birdHeight);
    DrawString(20, windowHeight - 35, "Score: " + Num2Str(score), colors[WHITE]);
    DrawString(windowWidth - 130, windowHeight - 35,
               "Lives: " + Num2Str(lives), colors[WHITE]);

    if (gameOver)
    {
        DrawString(460, 480, "GAME OVER", colors[WHITE]);
        DrawString(460, 450, "Final score: " + Num2Str(score), colors[WHITE]);
        DrawString(410, 420, "Press SPACE to restart", colors[WHITE]);
    }

    glutSwapBuffers();
}

void PrintableKeys(unsigned char key, int, int)
{
    if (key == KEY_ESC)
    {
        exit(0);
    }

    if (key == ' ')
    {
        if (gameOver)
        {
            score = 0;
            lives = 3;
            gameOver = false;
            restart();
        }
        else
        {
            birdVelocity = 6.5f;
        }
    }
}



void Timer(int)
{
    if (!gameOver)
    {
        moveBird();
        movePillar();

        if (collision())
        {
            lives--;
            if (lives == 0)
            {
                gameOver = true;
            }
            else
            {
                restart();
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(1000 / FPS, Timer, 0);
}



int main(int argc, char* argv[])
{
    InitRandomizer();
    restart();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("FLAPPY BIRD");
    SetCanvasSize(windowWidth, windowHeight);
    glutReshapeFunc(SetCanvasSize);
    glutIgnoreKeyRepeat(1);
    glutDisplayFunc(GameDisplay);
    glutKeyboardFunc(PrintableKeys);
    glutTimerFunc(1000 / FPS, Timer, 0);

    ///song of game

    system("pkill mpg123; mpg123 -q -l 0 song1.mp3 &");
glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_CONTINUE_EXECUTION);
glutCloseFunc([]{ system("pkill mpg123"); });
glutMainLoop();
system("pkill mpg123");
    
    return 0;
}
