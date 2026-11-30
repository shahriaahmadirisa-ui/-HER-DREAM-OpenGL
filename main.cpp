#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <cstring>

// ==========================================
// HER DREAM: FROM REALITY TO SUCCESS
// OpenGL Computer Graphics Project
// ==========================================

#define PI 3.14159265

int windowWidth = 1000;
int windowHeight = 700;

int currentScene = 1;

bool animationRunning = true;
bool autoMode = false;

float sunY = -0.75f;
float cloudX = -1.2f;
float bookAngle = 0.0f;
float clockAngle = 0.0f;
float dreamY = 0.0f;
float confettiY = 1.0f;
float girlMovement = 0.0f;
float starBlink = 0.0f;
float rotation = 0.0f;

int autoTimer = 0;

// ==========================================
// BASIC DRAWING FUNCTIONS
// ==========================================

void setColor(float r, float g, float b)
{
    glColor3f(r, g, b);
}

void rectangle(float x1, float y1,
               float x2, float y2)
{
    glBegin(GL_QUADS);

    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);

    glEnd();
}

void circle(float x, float y, float radius)
{
    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(x, y);

    for(int i = 0; i <= 100; i++)
    {
        float angle = 2 * PI * i / 100;

        glVertex2f(
            x + cos(angle) * radius,
            y + sin(angle) * radius
        );
    }

    glEnd();
}

void triangle(float x1, float y1,
              float x2, float y2,
              float x3, float y3)
{
    glBegin(GL_TRIANGLES);

    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);

    glEnd();
}

void line(float x1, float y1,
          float x2, float y2)
{
    glBegin(GL_LINES);

    glVertex2f(x1, y1);
    glVertex2f(x2, y2);

    glEnd();
}

void text(float x, float y, const char* str,
          void* font = GLUT_BITMAP_HELVETICA_18)
{
    glRasterPos2f(x, y);

    for(int i = 0; str[i] != '\0'; i++)
    {
        glutBitmapCharacter(font, str[i]);
    }
}

void background(float r, float g, float b)
{
    setColor(r, g, b);
    rectangle(-1, -1, 1, 1);
}

// ==========================================
// STAR ANIMATION
// ==========================================

void drawStars()
{
    setColor(1, 1, 0.8);

    for(int i = 0; i < 45; i++)
    {
        float x = -0.9f + (i * 0.173f);
        float y = 0.45f + (i % 4) * 0.12f;

        float size = 0.006f + 0.003f *
                     sin(starBlink + i);

        circle(x, y, size);
    }
}

// ==========================================
// MOON
// ==========================================

void drawMoon()
{
    setColor(1.0f, 0.95f, 0.7f);
    circle(0.72f, 0.72f, 0.11f);

    setColor(0.04f, 0.05f, 0.16f);
    circle(0.77f, 0.76f, 0.10f);
}

// ==========================================
// SUN
// ==========================================

void drawSun()
{
    setColor(1.0f, 0.75f, 0.1f);
    circle(0.65f, sunY, 0.13f);

    setColor(1.0f, 0.85f, 0.3f);

    for(int i = 0; i < 12; i++)
    {
        float angle = i * PI / 6;

        float x1 = 0.65f + cos(angle) * 0.15f;
        float y1 = sunY + sin(angle) * 0.15f;

        float x2 = 0.65f + cos(angle) * 0.19f;
        float y2 = sunY + sin(angle) * 0.19f;

        line(x1, y1, x2, y2);
    }
}

// ==========================================
// CLOUD
// ==========================================

void drawCloud(float x, float y)
{
    setColor(0.95f, 0.97f, 1.0f);

    circle(x, y, 0.055f);
    circle(x + 0.06f, y + 0.025f, 0.07f);
    circle(x + 0.13f, y, 0.055f);

    rectangle(x - 0.02f, y - 0.04f,
              x + 0.16f, y);
}

// ==========================================
// TREE
// ==========================================

void drawTree(float x, float y)
{
    setColor(0.35f, 0.16f, 0.06f);

    rectangle(x - 0.025f, y,
              x + 0.025f, y + 0.3f);

    setColor(0.05f, 0.35f, 0.12f);

    circle(x, y + 0.35f, 0.12f);
    circle(x - 0.07f, y + 0.27f, 0.09f);
    circle(x + 0.07f, y + 0.27f, 0.09f);
}

// ==========================================
// GRASS
// ==========================================

void drawGround()
{
    setColor(0.12f, 0.38f, 0.18f);

    rectangle(-1, -1, 1, -0.78f);

    drawTree(-0.82f, -0.78f);
    drawTree(0.90f, -0.78f);
}

// ==========================================
// WINDOW
// ==========================================

void drawWindow(bool day)
{
    setColor(0.30f, 0.15f, 0.08f);

    rectangle(0.28f, 0.05f,
              0.88f, 0.68f);

    if(day)
        setColor(0.35f, 0.72f, 0.95f);
    else
        setColor(0.03f, 0.04f, 0.18f);

    rectangle(0.31f, 0.08f,
              0.85f, 0.65f);

    // Window frame

    setColor(0.55f, 0.30f, 0.12f);

    rectangle(0.57f, 0.08f,
              0.60f, 0.65f);

    rectangle(0.31f, 0.35f,
              0.85f, 0.38f);

    if(day)
    {
        setColor(1, 0.8f, 0.1f);
        circle(0.73f, 0.52f, 0.06f);
    }
    else
    {
        setColor(1, 1, 0.8f);
        circle(0.73f, 0.52f, 0.05f);
    }
}

// ==========================================
// TABLE
// ==========================================

void drawTable()
{
    // Table top

    setColor(0.43f, 0.22f, 0.10f);

    rectangle(-0.78f, -0.37f,
              0.22f, -0.29f);

    // Table legs

    rectangle(-0.72f, -0.78f,
              -0.66f, -0.37f);

    rectangle(0.10f, -0.78f,
              0.16f, -0.37f);
}

// ==========================================
// BOOKS
// ==========================================

void drawBooks()
{
    setColor(0.8f, 0.12f, 0.18f);

    rectangle(-0.67f, -0.28f,
              -0.38f, -0.23f);

    setColor(0.12f, 0.30f, 0.8f);

    rectangle(-0.67f, -0.23f,
              -0.38f, -0.18f);

    setColor(0.95f, 0.68f, 0.08f);

    rectangle(-0.67f, -0.18f,
              -0.38f, -0.13f);

    setColor(1, 1, 1);

    line(-0.64f, -0.20f, -0.41f, -0.20f);
}

// ==========================================
// LAPTOP
// ==========================================

void drawLaptop()
{
    setColor(0.12f, 0.13f, 0.17f);

    rectangle(-0.20f, -0.27f,
              0.08f, -0.08f);

    setColor(0.15f, 0.55f, 0.85f);

    rectangle(-0.18f, -0.25f,
              0.06f, -0.10f);

    setColor(0.45f, 0.46f, 0.50f);

    rectangle(-0.23f, -0.29f,
              0.11f, -0.27f);

    setColor(0.7f, 0.9f, 1);

    circle(-0.06f, -0.17f, 0.015f);
}

// ==========================================
// STUDY LAMP
// ==========================================

void drawLamp()
{
    setColor(0.15f, 0.12f, 0.10f);

    rectangle(0.13f, -0.29f,
              0.17f, -0.13f);

    setColor(1.0f, 0.8f, 0.1f);

    triangle(
        0.08f, -0.13f,
        0.22f, -0.13f,
        0.15f, -0.02f
    );

    circle(0.15f, -0.10f, 0.02f);
}

// ==========================================
// GIRL CHARACTER
// ==========================================

void drawGirl()
{
    glPushMatrix();

    glTranslatef(0, girlMovement, 0);

    // Hair

    setColor(0.12f, 0.06f, 0.04f);

    circle(-0.40f, -0.24f, 0.105f);

    // Face

    setColor(1.0f, 0.72f, 0.55f);

    circle(-0.40f, -0.29f, 0.075f);

    // Hair

    setColor(0.12f, 0.06f, 0.04f);

    circle(-0.40f, -0.23f, 0.09f);

    rectangle(-0.49f, -0.36f,
              -0.45f, -0.20f);

    // Eye

    setColor(0.02f, 0.02f, 0.02f);

    circle(-0.37f, -0.29f, 0.008f);

    // Body

    setColor(0.65f, 0.12f, 0.42f);

    rectangle(-0.49f, -0.65f,
              -0.30f, -0.37f);

    // Neck

    setColor(1.0f, 0.72f, 0.55f);

    rectangle(-0.42f, -0.40f,
              -0.38f, -0.35f);

    // Arms

    setColor(1.0f, 0.72f, 0.55f);

    rectangle(-0.32f, -0.48f,
              -0.20f, -0.44f);

    // Hand

    circle(-0.20f, -0.46f, 0.025f);

    glPopMatrix();
}

// ==========================================
// CLOCK
// ==========================================

void drawClock()
{
    setColor(0.85f, 0.85f, 0.9f);

    circle(0.72f, -0.10f, 0.10f);

    setColor(0.15f, 0.15f, 0.15f);

    circle(0.72f, -0.10f, 0.085f);

    setColor(1, 1, 1);

    circle(0.72f, -0.10f, 0.075f);

    setColor(0, 0, 0);

    circle(0.72f, -0.10f, 0.008f);

    // Clock hands

    line(
        0.72f, -0.10f,
        0.72f + 0.05f * cos(clockAngle),
        -0.10f + 0.05f * sin(clockAngle)
    );

    line(
        0.72f, -0.10f,
        0.72f - 0.035f * sin(clockAngle),
        -0.10f + 0.035f * cos(clockAngle)
    );
}

// ==========================================
// STUDY ROOM
// ==========================================

void drawStudyRoom(bool day)
{
    drawWindow(day);

    drawTable();

    drawBooks();

    drawLaptop();

    drawLamp();

    drawGirl();
}

// ==========================================
// SCENE 1: HER REALITY
// ==========================================

void sceneReality()
{
    background(0.04f, 0.05f, 0.16f);

    drawStars();

    drawMoon();

    // Floor

    setColor(0.32f, 0.20f, 0.16f);

    rectangle(-1, -0.80f, 1, -0.76f);

    drawStudyRoom(false);

    drawClock();

    setColor(1, 1, 1);

    text(-0.88f, 0.88f,
         "SCENE 1 : HER REALITY");

    setColor(1.0f, 0.85f, 0.3f);

    text(-0.80f, 0.77f,
         "Every dream starts with a small step.");

    setColor(0.9f, 0.9f, 1);

    text(-0.80f, -0.92f,
         "She has a dream. She is working for it.");
}

// ==========================================
// SCENE 2: HER STRUGGLE
// ==========================================

void sceneStruggle()
{
    background(0.02f, 0.03f, 0.12f);

    drawStars();

    drawMoon();

    drawStudyRoom(false);

    drawClock();

    // Extra books

    glPushMatrix();

    glTranslatef(-0.53f, -0.05f, 0);

    glRotatef(bookAngle, 0, 0, 1);

    setColor(0.9f, 0.2f, 0.2f);

    rectangle(-0.12f, -0.08f,
              0.12f, -0.02f);

    setColor(0.2f, 0.4f, 0.9f);

    rectangle(-0.12f, -0.02f,
              0.12f, 0.04f);

    glPopMatrix();

    setColor(1, 0.85f, 0.3f);

    text(-0.85f, 0.88f,
         "SCENE 2 : HER STRUGGLE");

    setColor(1, 1, 1);

    text(-0.78f, 0.77f,
         "Hard work is the key to success.");

    text(-0.80f, -0.92f,
         "No excuses. Just dedication.");
}

// ==========================================
// DREAM BUBBLES
// ==========================================

void dreamBubble(float x, float y, const char* label)
{
    setColor(0.8f, 0.9f, 1.0f);

    circle(x, y, 0.10f);

    setColor(0.3f, 0.6f, 0.95f);

    circle(x, y, 0.085f);

    setColor(1, 1, 1);

    // Centered text

    float width = strlen(label) * 0.008f;

    text(x - width, y - 0.008f,
         label, GLUT_BITMAP_HELVETICA_12);
}

// ==========================================
// SCENE 3: HER DREAM
// ==========================================

void sceneDream()
{
    background(0.08f, 0.05f, 0.25f);

    // Stars

    drawStars();

    // Dream moon

    setColor(1.0f, 0.9f, 0.7f);

    circle(-0.70f, 0.65f, 0.12f);

    // Dream clouds

    drawCloud(cloudX, 0.60f);

    drawCloud(cloudX + 0.8f, 0.42f);

    // Dream bubbles

    dreamBubble(-0.55f, 0.20f + dreamY,
                "DREAM");

    dreamBubble(0.0f, 0.45f + dreamY,
                "SUCCESS");

    dreamBubble(0.55f, 0.20f + dreamY,
                "FUTURE");

    // Girl

    drawGirl();

    // Ground

    setColor(0.12f, 0.28f, 0.35f);

    rectangle(-1, -0.80f, 1, -0.75f);

    // Message

    setColor(1.0f, 0.85f, 0.2f);

    text(-0.85f, 0.88f,
         "SCENE 3 : HER DREAM");

    setColor(1, 1, 1);

    text(-0.65f, -0.92f,
         "She believes in her dreams.");
}

// ==========================================
// GRADUATION CAP
// ==========================================

void drawGraduationCap()
{
    // Cap

    setColor(0.04f, 0.04f, 0.07f);

    triangle(
        -0.12f, 0.38f,
        0.12f, 0.38f,
        0.0f, 0.48f
    );

    rectangle(-0.08f, 0.35f,
              0.08f, 0.39f);

    // Tassel

    setColor(1.0f, 0.8f, 0.1f);

    line(0.12f, 0.38f, 0.18f, 0.27f);

    circle(0.18f, 0.26f, 0.015f);
}

// ==========================================
// CONFETTI
// ==========================================

void drawConfetti()
{
    for(int i = 0; i < 35; i++)
    {
        float x = -0.9f + (i * 0.053f);

        float y = confettiY - (i % 5) * 0.12f;

        if(i % 3 == 0)
            setColor(1, 0.2f, 0.3f);
        else if(i % 3 == 1)
            setColor(1, 0.85f, 0.1f);
        else
            setColor(0.2f, 0.9f, 0.8f);

        glPushMatrix();

        glTranslatef(x, y, 0);

        glRotatef(rotation + i * 10, 0, 0, 1);

        rectangle(-0.012f, -0.025f,
                  0.012f, 0.025f);

        glPopMatrix();
    }
}

// ==========================================
// SCENE 4: HER SUCCESS
// ==========================================

void sceneSuccess()
{
    background(0.35f, 0.65f, 0.92f);

    // Sunrise

    drawSun();

    // Clouds

    drawCloud(cloudX, 0.65f);

    drawCloud(cloudX + 0.7f, 0.45f);

    // Ground

    drawGround();

    // Graduation cap

    glPushMatrix();

    glTranslatef(0, 0.10f, 0);

    glRotatef(rotation * 0.2f, 0, 0, 1);

    drawGraduationCap();

    glPopMatrix();

    // Confetti

    drawConfetti();

    setColor(0.05f, 0.08f, 0.25f);

    text(-0.80f, 0.88f,
         "SCENE 4 : HER SUCCESS");

    setColor(1, 1, 1);

    text(-0.55f, 0.68f,
         "SHE DID IT!");

    setColor(1.0f, 0.9f, 0.1f);

    text(-0.48f, -0.50f,
         "NEVER GIVE UP!");
}

// ==========================================
// FINAL SCENE: HER DREAM
// ==========================================

void sceneFinal()
{
    background(0.04f, 0.03f, 0.17f);

    drawStars();

    // Glowing circle effect

    for(int i = 5; i >= 1; i--)
    {
        setColor(
            0.12f * i,
            0.07f * i,
            0.15f * i
        );

        circle(0, 0.15f, 0.12f * i);
    }

    // Graduation cap

    glPushMatrix();

    glTranslatef(0, 0.15f, 0);

    glRotatef(rotation * 0.2f, 0, 0, 1);

    drawGraduationCap();

    glPopMatrix();

    // Main Title

    setColor(1.0f, 0.80f, 0.15f);

    text(-0.38f, 0.60f,
         "HER DREAM",
         GLUT_BITMAP_TIMES_ROMAN_24);

    // Subtitle

    setColor(1, 1, 1);

    text(-0.48f, 0.48f,
         "FROM REALITY TO SUCCESS");

    // Decorative line

    setColor(1.0f, 0.75f, 0.1f);

    line(-0.55f, 0.40f, 0.55f, 0.40f);

    // Final Message

    setColor(1, 1, 1);

    text(-0.37f, -0.15f,
         "DREAM");

    setColor(1, 0.85f, 0.2f);

    text(-0.37f, -0.28f,
         "BELIEVE");

    setColor(0.4f, 1, 0.7f);

    text(-0.37f, -0.41f,
         "ACHIEVE");

    // Footer

    setColor(0.8f, 0.8f, 0.9f);

    text(-0.42f, -0.80f,
         "Believe in Yourself!");

    text(-0.32f, -0.90f,
         "THE END");
}

// ==========================================
// DISPLAY FUNCTION
// ==========================================

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();

    switch(currentScene)
    {
        case 1:
            sceneReality();
            break;

        case 2:
            sceneStruggle();
            break;

        case 3:
            sceneDream();
            break;

        case 4:
            sceneSuccess();
            break;

        case 5:
            sceneFinal();
            break;
    }

    // Control information

    setColor(0.9f, 0.9f, 0.9f);

    text(-0.95f, -0.98f,
         "1-5: Scenes | SPACE: Pause | A: Auto | ESC: Exit",
         GLUT_BITMAP_8_BY_13);

    glutSwapBuffers();
}

// ==========================================
// ANIMATION FUNCTION
// ==========================================

void update(int value)
{
    if(animationRunning)
    {
        // Sun movement

        if(sunY < 0.55f)
            sunY += 0.002f;
        else
            sunY = -0.75f;

        // Cloud movement

        cloudX += 0.002f;

        if(cloudX > 1.3f)
            cloudX = -1.3f;

        // Book movement

        bookAngle = 5.0f *
                    sin(glutGet(GLUT_ELAPSED_TIME) * 0.001f);

        // Clock movement

        clockAngle += 0.04f;

        // Dream animation

        dreamY = 0.03f *
                 sin(glutGet(GLUT_ELAPSED_TIME) * 0.002f);

        // Girl movement

        girlMovement = 0.005f *
                       sin(glutGet(GLUT_ELAPSED_TIME) * 0.003f);

        // Star animation

        starBlink += 0.08f;

        // Confetti

        confettiY -= 0.012f;

        if(confettiY < -0.5f)
            confettiY = 1.0f;

        // Rotation

        rotation += 1.0f;

        // Automatic scene transition

        if(autoMode)
        {
            autoTimer++;

            if(autoTimer >= 300)
            {
                currentScene++;

                if(currentScene > 5)
                    currentScene = 1;

                autoTimer = 0;
            }
        }
    }

    glutPostRedisplay();

    glutTimerFunc(30, update, 0);
}

// ==========================================
// KEYBOARD FUNCTION
// ==========================================

void keyboard(unsigned char key, int x, int y)
{
    switch(key)
    {
        case '1':
            currentScene = 1;
            autoTimer = 0;
            break;

        case '2':
            currentScene = 2;
            autoTimer = 0;
            break;

        case '3':
            currentScene = 3;
            autoTimer = 0;
            break;

        case '4':
            currentScene = 4;
            autoTimer = 0;
            break;

        case '5':
            currentScene = 5;
            autoTimer = 0;
            break;

        case ' ':
            animationRunning = !animationRunning;
            break;

        case 'a':
        case 'A':
            autoMode = !autoMode;
            autoTimer = 0;
            break;

        case 27:
            exit(0);
            break;
    }

    glutPostRedisplay();
}

// ==========================================
// RESHAPE FUNCTION
// ==========================================

void reshape(int w, int h)
{
    windowWidth = w;
    windowHeight = h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(-1, 1, -1, 1);

    glMatrixMode(GL_MODELVIEW);
}

// ==========================================
// INITIALIZATION
// ==========================================

void init()
{
    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(-1, 1, -1, 1);

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(
        windowWidth,
        windowHeight
    );

    glutInitWindowPosition(100, 50);

    glutCreateWindow(
        "HER DREAM - From Reality to Success"
    );

    init();

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutTimerFunc(30, update, 0);

    glutMainLoop();

    return 0;
}
