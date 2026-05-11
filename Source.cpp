// ======================================================
// CARTOON TANK - OPENGL FREEGLUT
// ======================================================

#include <GL/freeglut.h>
#include <math.h>
#include <vector>
#include <stdlib.h>
#include <time.h>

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
// =====================================
// TARGET
// =====================================

float targetX = 15.0f;
float targetZ = -10.0f;

float targetRadius = 1.2f;

int score = 0;

bool firstPerson = false;

// ======================================================
// ĐẠN
// ======================================================

struct Bullet
{
    float x, y, z;

    float dx, dy, dz;

    bool active;

    float life;

    float size;

    bool explosionParticle;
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
// TARGET
// ======================================================

void drawTarget()
{
    glPushMatrix();

    glTranslatef(targetX, 2.5f, targetZ);

    glRotatef(90, 0, 0, 1);

    GLUquadric* quad =
        gluNewQuadric();

    // =========================
    // VÒNG NGOÀI
    // =========================

    glColor3f(1, 0, 0);

    gluDisk(
        quad,
        0.0f,
        1.2f,
        40,
        1
    );

    // =========================
    // VÒNG GIỮA
    // =========================

    glColor3f(1, 1, 1);

    gluDisk(
        quad,
        0.0f,
        0.8f,
        40,
        1
    );

    // =========================
    // HỒNG TÂM
    // =========================

    glColor3f(1, 0, 0);

    gluDisk(
        quad,
        0.0f,
        0.35f,
        40,
        1
    );

    gluDeleteQuadric(quad);

    glPopMatrix();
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

    if (firstPerson)
    {
        return;
    }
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

    b.life = 1.0f;

    b.size = 0.22f;

    b.explosionParticle = false;

    bullets.push_back(b);
}
// ======================================================
// MOVE TARGET
// ======================================================

void moveTarget()
{
    targetX =
        (rand() % 80) - 40;

    targetZ =
        (rand() % 80) - 40;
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

            bullets[i].life -= 0.01f;

            if (bullets[i].life <= 0)
            {
                bullets[i].active = false;
            }
            // =====================================
            // COLLISION WITH TARGET
            // =====================================

            float dx =
                bullets[i].x - targetX;

            float dz =
                bullets[i].z - targetZ;

            float distance =
                sqrt(dx * dx + dz * dz);

            if (
                distance < targetRadius &&
                bullets[i].y > 1.5f &&
                bullets[i].y < 3.5f
                )
            {
                bullets[i].active = false;

                score++;

                printf(
                    "TARGET HIT! SCORE: %d\n",
                    score
                );

                moveTarget();
            }

            if (
                bullets[i].y < 0 &&
                !bullets[i].explosionParticle
                )
            {
                // FLASH EXPLOSION

                for (int k = 0; k < 15; k++)
                {
                    Bullet e;

                    e.x = bullets[i].x;
                    e.y = 0.1f;
                    e.z = bullets[i].z;

                    e.dx =
                        (rand() % 100 - 50) / 300.0f;

                    e.dy =
                        (rand() % 100) / 250.0f;

                    e.dz =
                        (rand() % 100 - 50) / 300.0f;

                    e.active = true;

                    e.life = 0.5f;

                    e.size = 0.08f;

                    e.explosionParticle = true;

                    bullets.push_back(e);
                }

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
        if (!bullets[i].active)
            continue;

        // =====================================
        // TRAIL SMOKE
        // =====================================

        for (int t = 1; t <= 8; t++)
        {
            float px =
                bullets[i].x -
                bullets[i].dx * t * 1.5f;

            float py =
                bullets[i].y -
                bullets[i].dy * t * 1.5f;

            float pz =
                bullets[i].z -
                bullets[i].dz * t * 1.5f;

            float alpha =
                1.0f - t / 8.0f;

            glColor4f(
                0.3f,
                0.3f,
                0.3f,
                alpha
            );

            glPushMatrix();

            glTranslatef(px, py, pz);

            glutSolidSphere(
                0.08f * alpha,
                8,
                8
            );

            glPopMatrix();
        }

        // =====================================
        // FIRE GLOW
        // =====================================

        glColor3f(1.0f, 0.5f, 0.0f);

        glPushMatrix();

        glTranslatef(
            bullets[i].x,
            bullets[i].y,
            bullets[i].z
        );

        glutSolidSphere(
            bullets[i].size * 1.8f,
            16,
            16
        );

        glPopMatrix();

        // =====================================
        // CORE BULLET
        // =====================================

        glColor3f(1.0f, 1.0f, 0.2f);

        glPushMatrix();

        glTranslatef(
            bullets[i].x,
            bullets[i].y,
            bullets[i].z
        );

        glutSolidSphere(
            bullets[i].size,
            20,
            20
        );

        glPopMatrix();

        // =====================================
        // TRAIL LINE
        // =====================================

        glLineWidth(3);

        glBegin(GL_LINES);

        glColor3f(1, 0.7f, 0);

        glVertex3f(
            bullets[i].x,
            bullets[i].y,
            bullets[i].z
        );

        glColor3f(1, 0, 0);

        glVertex3f(
            bullets[i].x -
            bullets[i].dx * 4,

            bullets[i].y -
            bullets[i].dy * 4,

            bullets[i].z -
            bullets[i].dz * 4
        );

        glEnd();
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
// CROSSHAIR
// ======================================================

void drawCrosshair()
{
    // =====================================
    // CHUYỂN SANG 2D
    // =====================================

    glMatrixMode(GL_PROJECTION);

    glPushMatrix();

    glLoadIdentity();

    gluOrtho2D(0, 1400, 0, 800);

    glMatrixMode(GL_MODELVIEW);

    glPushMatrix();

    glLoadIdentity();

    // =====================================
    // TẮT LIGHTING
    // =====================================

    glDisable(GL_LIGHTING);

    // =====================================
    // DẤU CỘNG
    // =====================================

    glColor3f(1, 0, 0);

    int cx = 700;
    int cy = 400;

    glLineWidth(2);

    glBegin(GL_LINES);

    // ngang

    glVertex2f(cx - 15, cy);
    glVertex2f(cx + 15, cy);

    // dọc

    glVertex2f(cx, cy - 15);
    glVertex2f(cx, cy + 15);

    glEnd();

    // =====================================
    // BẬT LẠI
    // =====================================

    glEnable(GL_LIGHTING);

    // =====================================
    // RESTORE MATRIX
    // =====================================

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);

    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
}
// ======================================================
// MINIMAP
// ======================================================

// ======================================================
// MINIMAP
// ======================================================

void drawMiniMap()
{
    // =====================================
    // LƯU MATRIX
    // =====================================

    glMatrixMode(GL_PROJECTION);

    glPushMatrix();

    glLoadIdentity();

    // LẤY SIZE WINDOW THẬT
    int width =
        glutGet(GLUT_WINDOW_WIDTH);

    int height =
        glutGet(GLUT_WINDOW_HEIGHT);

    gluOrtho2D(0, width, 0, height);

    glMatrixMode(GL_MODELVIEW);

    glPushMatrix();

    glLoadIdentity();

    // =====================================
    // TẮT 3D
    // =====================================

    glDisable(GL_LIGHTING);

    glDisable(GL_DEPTH_TEST);

    // =====================================
    // VỊ TRÍ MAP
    // =====================================

    int mapSize = 220;

    int mapX = width - mapSize - 20;

    int mapY = height - mapSize - 20;

    // =====================================
    // NỀN
    // =====================================

    glColor3f(0.05f, 0.05f, 0.05f);

    glBegin(GL_QUADS);

    glVertex2f(mapX, mapY);

    glVertex2f(mapX + mapSize, mapY);

    glVertex2f(mapX + mapSize, mapY + mapSize);

    glVertex2f(mapX, mapY + mapSize);

    glEnd();

    // =====================================
    // VIỀN
    // =====================================

    glColor3f(1, 1, 1);

    glLineWidth(2);

    glBegin(GL_LINE_LOOP);

    glVertex2f(mapX, mapY);

    glVertex2f(mapX + mapSize, mapY);

    glVertex2f(mapX + mapSize, mapY + mapSize);

    glVertex2f(mapX, mapY + mapSize);

    glEnd();

    // =====================================
    // WORLD -> MAP
    // =====================================

    float scale = mapSize / 100.0f;

    // =====================================
    // XE TĂNG
    // =====================================

    float tankMapX =
        mapX + mapSize / 2 + tankX * scale;

    float tankMapY =
        mapY + mapSize / 2 + tankZ * scale;

    glColor3f(0, 1, 0);

    glPointSize(10);

    glBegin(GL_POINTS);

    glVertex2f(
        tankMapX,
        tankMapY
    );

    glEnd();

    // =====================================
    // HƯỚNG XE
    // =====================================

    float rad =
        tankAngle * 3.14159f / 180.0f;

    float dirX =
        cos(rad) * 15;

    float dirY =
        -sin(rad) * 15;

    glBegin(GL_LINES);

    glVertex2f(
        tankMapX,
        tankMapY
    );

    glVertex2f(
        tankMapX + dirX,
        tankMapY + dirY
    );

    glEnd();

    // =====================================
    // TARGET
    // =====================================

    float targetMapX =
        mapX + mapSize / 2 + targetX * scale;

    float targetMapY =
        mapY + mapSize / 2 + targetZ * scale;

    glColor3f(1, 0, 0);

    glPointSize(12);

    glBegin(GL_POINTS);

    glVertex2f(
        targetMapX,
        targetMapY
    );

    glEnd();

    // =====================================
    // RESTORE
    // =====================================

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);

    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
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

    float rad =
        tankAngle * 3.14159f / 180.0f;

    if (!firstPerson)
    {
        // =====================================
        // THIRD PERSON
        // =====================================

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
    }
    else
    {
        // =====================================
   // FPS THEO THÁP PHÁO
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
        // VỊ TRÍ CAMERA
        // =====================================

        float eyeX =
            tankX + cos(finalYaw) * 0.8f;

        float eyeY =
            2.6f;

        float eyeZ =
            tankZ - sin(finalYaw) * 0.8f;

        // =====================================
        // VECTOR HƯỚNG NHÌN
        // =====================================

        float dirX =
            cos(finalYaw) * cos(cannonRad);

        float dirY =
            sin(cannonRad);

        float dirZ =
            -sin(finalYaw) * cos(cannonRad);

        // =====================================
        // ĐIỂM NHÌN
        // =====================================

        float centerX =
            eyeX + dirX * 20.0f;

        float centerY =
            2.6f + dirY * 20.0f;

        float centerZ =
            eyeZ + dirZ * 20.0f;

        gluLookAt(
            eyeX,
            eyeY,
            eyeZ,

            centerX,
            centerY,
            centerZ,

            0,
            1,
            0
        );
    }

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

    drawTarget();

    drawTank();

    drawBullets();

    if (firstPerson)
    {
        drawCrosshair();
    }

    drawMiniMap();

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
    case 'q':

        firstPerson = !firstPerson;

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

    srand(time(0));

    init();

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(specialKeys);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}