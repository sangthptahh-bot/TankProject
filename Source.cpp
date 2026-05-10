// ======================================================
// CARTOON TANK - OPENGL FREEGLUT
// ======================================================

#include <GL/freeglut.h>
#include <math.h>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;

// ======================================================
// BIẾN TOÀN CỤC
// ======================================================

float tankX = 0.0f;
float tankZ = 0.0f;

float tankAngle = 0.0f;

float turretAngle = 0.0f;
float cannonAngle = 0.0f;

// ======================================================
// ĐẠN
// ======================================================

struct Bullet
{
    float x, y, z;

    float dx, dy, dz;

    bool active;
};

vector<Bullet> bullets;
GLuint groundTexture;
GLuint skyTexture;

GLuint loadTexture(const char* filename)
{
    GLuint texture;

    glGenTextures(1, &texture);

    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    stbi_set_flip_vertically_on_load(true);

    int width;
    int height;
    int channels;

    unsigned char* data =
        stbi_load(
            filename,
            &width,
            &height,
            &channels,
            0
        );

    if (!data)
    {
        printf("FAILED TO LOAD: %s\n", filename);
    }

    if (data)
    {
        GLenum format =
            channels == 4 ?
            GL_RGBA :
            GL_RGB;

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            format,
            width,
            height,
            0,
            format,
            GL_UNSIGNED_BYTE,
            data
        );


    }

    stbi_image_free(data);

    return texture;
}
// ======================================================
// HÀM VẼ CUBE
// ======================================================

void drawBox(
    float x,
    float y,
    float z,
    float w,
    float h,
    float d,
    float r,
    float g,
    float b
)
{
    glColor3f(r, g, b);

    glPushMatrix();

    glTranslatef(x, y, z);

    glScalef(w, h, d);

    glutSolidCube(1.0f);

    glPopMatrix();
}

// ======================================================
// HÀM VẼ CYLINDER
// ======================================================

void drawCylinder(
    float x,
    float y,
    float z,
    float radius,
    float height,
    int slices,
    float r,
    float g,
    float b,
    bool horizontal = false
)
{
    glColor3f(r, g, b);

    glPushMatrix();

    glTranslatef(x, y, z);

    if (horizontal)
    {
        glRotatef(90, 0, 1, 0);
    }

    GLUquadric* quad = gluNewQuadric();

    gluCylinder(
        quad,
        radius,
        radius,
        height,
        slices,
        slices
    );

    gluDeleteQuadric(quad);

    glPopMatrix();
}

// ======================================================
// GROUND
// ======================================================

void drawGround()
{
    glBindTexture(
        GL_TEXTURE_2D,
        groundTexture
    );

    glColor3f(1, 1, 1);

    glBegin(GL_QUADS);

    glNormal3f(0, 1, 0);

    glTexCoord2f(0, 0);
    glVertex3f(-50, 0, -50);

    glTexCoord2f(40, 0);
    glVertex3f(50, 0, -50);

    glTexCoord2f(40, 40);
    glVertex3f(50, 0, 50);

    glTexCoord2f(0, 40);
    glVertex3f(-50, 0, 50);

    glEnd();
}

// ======================================================
// THÂN XE
// ======================================================

void drawBody()
{
    // THÂN DƯỚI

    drawBox(
        0,
        0.4f,
        0,
        6.0f,
        0.8f,
        3.5f,
        0.35f,
        0.55f,
        0.25f
    );

    // PHẦN NGHIÊNG TRÊN

    drawBox(
        0,
        1.0f,
        0,
        4.5f,
        0.6f,
        2.4f,
        0.4f,
        0.65f,
        0.30f
    );

    // NẮP TRƯỚC

    drawBox(
        0,
        1.25f,
        1.6f,
        2.0f,
        0.3f,
        2.0f,
        0.45f,
        0.70f,
        0.35f
    );

    // LỖ THÔNG GIÓ

    for (int i = 0; i < 4; i++)
    {
        drawBox(
            -2.0f,
            1.15f,
            -0.5f + i * 0.25f,
            0.7f,
            0.05f,
            0.1f,
            0.15f,
            0.15f,
            0.15f
        );
    }
}

// ======================================================
// BÁNH XE
// ======================================================

void drawWheel(float x, float z)
{
    glPushMatrix();

    glTranslatef(x, -0.25f, z);

    glRotatef(90, 0, 1, 0);

    GLUquadric* quad =
        gluNewQuadric();

    // =================================
    // LỐP NGOÀI
    // =================================

    glColor3f(0.08f, 0.08f, 0.08f);

    gluCylinder(
        quad,
        0.42f,
        0.42f,
        0.35f,
        30,
        30
    );

    // MẶT TRƯỚC

    gluDisk(
        quad,
        0.0f,
        0.42f,
        30,
        1
    );

    // =================================
    // MẶT SAU
    // =================================

    glTranslatef(0, 0, 0.35f);

    gluDisk(
        quad,
        0.0f,
        0.42f,
        30,
        1
    );

    // =================================
    // TÂM BÁNH
    // =================================

    glTranslatef(0, 0, -0.18f);

    glColor3f(0.95f, 0.95f, 0.9f);

    glutSolidSphere(
        0.16f,
        20,
        20
    );

    // =================================
    // TRỤC
    // =================================

    glColor3f(0.1f, 0.1f, 0.1f);

    glutSolidSphere(
        0.05f,
        10,
        10
    );

    gluDeleteQuadric(quad);

    glPopMatrix();
}

// ======================================================
// TRACKS
// ======================================================

void drawTracks()
{
    // TRACK LEFT

    drawBox(
        0,
        -0.2f,
        -1.6f,
        6.5f,
        1.0f,
        0.7f,
        0.15f,
        0.15f,
        0.15f
    );

    // TRACK RIGHT

    drawBox(
        0,
        -0.2f,
        1.6f,
        6.5f,
        1.0f,
        0.7f,
        0.15f,
        0.15f,
        0.15f
    );
}

// ======================================================
// HỆ THỐNG BÁNH
// ======================================================

void drawWheels()
{
    // LEFT

    for (int i = -2; i <= 2; i++)
    {
        drawWheel(i * 1.1f, -1.6f);
    }

    // RIGHT

    for (int i = -2; i <= 2; i++)
    {
        drawWheel(i * 1.1f, 1.6f);
    }
}

// ======================================================
// THÁP PHÁO
// ======================================================

void drawTurret()
{
    glPushMatrix();

    glRotatef(turretAngle, 0, 1, 0);

    // THÁP

    drawBox(
        0,
        1.8f,
        0,
        3.0f,
        1.7f,
        2.0f,
        0.30f,
        0.65f,
        0.30f
    );

    // NẮP THÁP

    drawBox(
        0,
        2.25f,
        0,
        1.2f,
        0.3f,
        1.0f,
        0.35f,
        0.75f,
        0.35f
    );

    // ỐNG SÚNG GẮN

    drawCylinder(
        1.35f,
        1.95f,
        0,
        0.25f,
        0.4f,
        20,
        0.30f,
        0.65f,
        0.30f,
        true
    );

    glPopMatrix();
}

// ======================================================
// NÒNG PHÁO
// ======================================================

void drawCannon()
{
    glPushMatrix();

    glRotatef(turretAngle, 0, 1, 0);

    glTranslatef(1.6f, 1.95f, 0);

    glRotatef(cannonAngle, 0, 0, 1);

    // NÒNG

    drawCylinder(
        0,
        0,
        0,
        0.18f,
        4.5f,
        20,
        0.50f,
        0.75f,
        0.25f,
        true
    );

    // ĐẦU NÒNG

    drawCylinder(
        4.3f,
        0,
        0,
        0.28f,
        0.6f,
        20,
        0.45f,
        0.65f,
        0.20f,
        true
    );

    glPopMatrix();
}

// ======================================================
// ANTENNA
// ======================================================

void drawAntenna()
{
    drawCylinder(
        -1.2f,
        2.3f,
        -0.7f,
        0.03f,
        2.0f,
        10,
        0,
        0,
        0
    );
}

// ======================================================
// XE TĂNG
// ======================================================

void drawTank()
{
    glPushMatrix();

    glTranslatef(tankX, 1.0f, tankZ);

    glRotatef(tankAngle, 0, 1, 0);

    drawTracks();

    drawWheels();

    drawBody();

    drawTurret();

    drawCannon();

    drawAntenna();

    glPopMatrix();
}

// ======================================================
// BẮN ĐẠN
// ======================================================

void shootBullet()
{
    Bullet b;

    // =====================================
    // DEGREE -> RADIAN
    // =====================================

    float tankRad =
        tankAngle * 3.14159f / 180.0f;

    float turretRad =
        turretAngle * 3.14159f / 180.0f;

    float cannonRad =
        cannonAngle * 3.14159f / 180.0f;

    // =====================================
    // GÓC CUỐI
    // =====================================

    float finalYaw =
        tankRad + turretRad;

    // =====================================
    // VECTOR HƯỚNG
    // =====================================

    float dirX =
        cos(finalYaw) * cos(cannonRad);

    float dirY =
        sin(cannonRad);

    float dirZ =
        -sin(finalYaw) * cos(cannonRad);

    // =====================================
    // VỊ TRÍ GỐC NÒNG
    // =====================================

    float cannonBaseX =
        tankX + cos(finalYaw) * 1.6f;

    float cannonBaseY =
        2.95f;

    float cannonBaseZ =
        tankZ - sin(finalYaw) * 1.6f;

    // =====================================
    // ĐẦU NÒNG
    // =====================================

    float cannonLength = 4.8f;

    b.x =
        cannonBaseX + dirX * cannonLength;

    b.y =
        cannonBaseY + dirY * cannonLength;

    b.z =
        cannonBaseZ + dirZ * cannonLength;

    // =====================================
    // VẬN TỐC
    // =====================================

    float speed = 0.7f;

    b.dx = dirX * speed;
    b.dy = dirY * speed;
    b.dz = dirZ * speed;

    b.active = true;

    bullets.push_back(b);
}
// ======================================================
// UPDATE ĐẠN
// ======================================================

void updateBullets()
{
    for (int i = 0; i < bullets.size(); i++)
    {
        if (bullets[i].active)
        {
            bullets[i].x += bullets[i].dx;

            bullets[i].y += bullets[i].dy;

            bullets[i].z += bullets[i].dz;

            bullets[i].dy -= 0.004f;

            if (bullets[i].y < 0)
            {
                bullets[i].active = false;
            }
        }
    }
}

// ======================================================
// DRAW BULLETS
// ======================================================

void drawBullets()
{
    glDisable(GL_LIGHTING);

    for (int i = 0; i < bullets.size(); i++)
    {
        if (bullets[i].active)
        {
            // ĐẠN

            glColor3f(1, 0.6f, 0);

            glPushMatrix();

            glTranslatef(
                bullets[i].x,
                bullets[i].y,
                bullets[i].z
            );

            glutSolidSphere(0.18f, 16, 16);

            glPopMatrix();

            // TRAIL

            glColor3f(1, 1, 0);

            glBegin(GL_LINES);

            glVertex3f(
                bullets[i].x,
                bullets[i].y,
                bullets[i].z
            );

            glVertex3f(
                bullets[i].x - bullets[i].dx * 2,
                bullets[i].y - bullets[i].dy * 2,
                bullets[i].z - bullets[i].dz * 2
            );

            glEnd();
        }
    }

    glEnable(GL_LIGHTING);
}
void drawSky()
{
    glDisable(GL_LIGHTING);

    glBindTexture(
        GL_TEXTURE_2D,
        skyTexture
    );

    glColor3f(1, 1, 1);

    float size = 300.0f;

    glPushMatrix();

    glTranslatef(
        tankX,
        0,
        tankZ
    );

    glBegin(GL_QUADS);

    // BACK

    glTexCoord2f(0, 0);
    glVertex3f(-size, -5, -size);

    glTexCoord2f(1, 0);
    glVertex3f(size, -5, -size);

    glTexCoord2f(1, 1);
    glVertex3f(size, size, -size);

    glTexCoord2f(0, 1);
    glVertex3f(-size, size, -size);

    // FRONT

    glTexCoord2f(0, 0);
    glVertex3f(-size, -5, size);

    glTexCoord2f(1, 0);
    glVertex3f(size, -5, size);

    glTexCoord2f(1, 1);
    glVertex3f(size, size, size);

    glTexCoord2f(0, 1);
    glVertex3f(-size, size, size);

    glEnd();

    glPopMatrix();

    glEnable(GL_LIGHTING);
}

// ======================================================
// DISPLAY
// ======================================================

void display()
{
    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glLoadIdentity();

    // CAMERA

    gluLookAt(
        tankX + 18,
        14,
        tankZ + 18,

        tankX,
        1,
        tankZ,

        0,
        1,
        0
    );

    // LIGHT

    GLfloat lightPos[] =
    {
        20.0f,
        30.0f,
        20.0f,
        1.0f
    };

    GLfloat ambient[] =
    {
        0.4f,
        0.4f,
        0.4f,
        1.0f
    };

    GLfloat diffuse[] =
    {
        1.0f,
        1.0f,
        1.0f,
        1.0f
    };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);

    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

    drawSky();

    drawGround();

    drawTank();

    drawBullets();

    glutSwapBuffers();
}

// ======================================================
// KEYBOARD
// ======================================================

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'a':

        turretAngle += 5;

        break;

    case 'd':

        turretAngle -= 5;

        break;

    case 'w':

        cannonAngle += 2;

        if (cannonAngle > 35)
            cannonAngle = 35;

        break;

    case 's':

        cannonAngle -= 2;

        if (cannonAngle < -5)
            cannonAngle = -5;

        break;

    case ' ':

        shootBullet();

        break;
    }

    glutPostRedisplay();
}

// ======================================================
// SPECIAL KEYS
// ======================================================

void specialKeys(int key, int x, int y)
{
    float speed = 0.5f;

    float rad =
        tankAngle * 3.14159f / 180.0f;

    switch (key)
    {
    case GLUT_KEY_UP:

        tankX += cos(rad) * speed;

        tankZ -= sin(rad) * speed;

        break;

    case GLUT_KEY_DOWN:

        tankX -= cos(rad) * speed;

        tankZ += sin(rad) * speed;

        break;

    case GLUT_KEY_LEFT:

        tankAngle += 5;

        break;

    case GLUT_KEY_RIGHT:

        tankAngle -= 5;

        break;
    }

    glutPostRedisplay();
}

// ======================================================
// UPDATE
// ======================================================

void update(int value)
{
    updateBullets();

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// ======================================================
// INIT
// ======================================================

void init()
{
    glClearColor(
        0.55f,
        0.8f,
        1.0f,
        1.0f
    );

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);

    glEnable(GL_LIGHT0);

    glEnable(GL_COLOR_MATERIAL);

    glEnable(GL_NORMALIZE);
    glEnable(GL_TEXTURE_2D);


    groundTexture =
        loadTexture("data/grass.bmp");

    skyTexture =
        loadTexture("data/sky.bmp");
}

// ======================================================
// RESHAPE
// ======================================================

void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluPerspective(
        45.0,
        (float)w / h,
        1.0,
        300.0
    );

    glMatrixMode(GL_MODELVIEW);
}

// ======================================================
// MAIN
// ======================================================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(1400, 800);

    glutCreateWindow("Cartoon Tank");

    init();

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(specialKeys);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}