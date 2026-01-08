#include <GL/freeglut.h>
#include <cmath>
#include <iostream>

// ---------------------------------- global variabel
const float PI = 3.14159265f;
const float MOVE_SPEED = 0.01f;
const float MOUSE_SENSITIVITY = 0.002f;
float angle1 = 0.0f;

// Variabel Kamera (TIDAK DIUBAH)
float cameraPosX = 0.0f, cameraPosY = 3.0f, cameraPosZ = 8.0f;
float cameraYaw = 0.0f, cameraPitch = -20.0f;
int lastMouseX = 0, lastMouseY = 0;
bool mouseActive = false;
bool keys[256] = {false};

int windowWidth = 1200, windowHeight = 800;

// Variabel Pencahayaan
bool lightingEnabled = true;
int lightMode = 1;
bool isDirectional = false;
bool isSpotlight = false;
float spotCutoff = 45.0f;
float spotExponent = 2.0f;
float linearAttenuation = 0.0f;
bool isShiny = true;

// ---------------------------------- fungsi pencahayaan
void initLighting() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glShadeModel(GL_SMOOTH);

    GLfloat mat_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat mat_shininess[] = {50.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

void updateLightingLogic() {
    if (!lightingEnabled) {
        glDisable(GL_LIGHTING);
        return;
    }
    glEnable(GL_LIGHTING);

    GLfloat val_ambient[] = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat val_diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat val_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat val_black[] = {0.0f, 0.0f, 0.0f, 1.0f};

    if (lightMode == 1) {
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_specular);
    } else if (lightMode == 2) {
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_black);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_black);
    } else if (lightMode == 3) {
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_black);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_black);
    } else if (lightMode == 4) {
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_black);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_black);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_specular);
    }

    GLfloat w_component = isDirectional ? 0.0f : 1.0f;
    GLfloat light_pos[] = {0.0f, 5.0f, 0.0f, w_component};
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    if (isSpotlight) {
        GLfloat spotDir[] = {0.0f, -1.0f, 0.0f};
        glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, spotDir);
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, spotCutoff);
        glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, spotExponent);
    } else {
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 180.0f);
    }

    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, linearAttenuation);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.0f);

    if (isShiny) {
        GLfloat mat_spec[] = {1.0f, 1.0f, 1.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    } else {
        GLfloat mat_spec[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    }
}

void drawOpikArea(){
    glPushMatrix();
        glColor3f(0.2f, 0.2f, 0.2f); // Abu-abu gelap (Batu/Marmer)
        glTranslatef(-10.0f, 1.0f, 10.0f); // Naikkan setengah tinggi podium
        glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        glScalef(2.0f, 2.0f, 2.0f);     // Ukuran podium
        glutSolidCube(1.0f);
    glPopMatrix();
}
void drawRezaArea(){
    glPushMatrix();
        glColor3f(0.2f, 0.2f, 0.2f); // Abu-abu gelap (Batu/Marmer)
        glTranslatef(10.0f, 1.0f, 10.0f); // Naikkan setengah tinggi podium
        glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        glScalef(2.0f, 2.0f, 2.0f);     // Ukuran podium
        glutSolidCube(1.0f);
    glPopMatrix();
}

void drawAndreArea(){      //Andreeeeeeeeeeeeeeeee
    glPushMatrix();
    glColor3f(0.2f, 0.2f, 0.2f);
    glTranslatef(10.0f, 1.0f, -10.0f);
    glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
    glScalef(2.0f, 2.0f, 2.0f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    GLUquadric* q = gluNewQuadric();
    
    glPushMatrix();
    glTranslatef(10.0f, 1.0f, -10.0f);
    glRotatef(angle1, 0.0f, 1.0f, 0.0f); 
        glRotatef(5.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(12.0f, 1.0f, 0.0f, 0.0f);

        // GAGANG 
        glColor3f(0.4f, 0.2f, 0.1f);
        gluCylinder(q, 0.08f, 0.08f, 4.5f, 16, 4);

        //  TUSUKAN 
        glTranslatef(0.0f, 0.0f, 4.5f);
        glColor3f(0.8f, 0.8f, 0.9f);

        // TUSUK TENGAH
        glPushMatrix();
            gluCylinder(q, 0.06f, 0.0f, 1.2f, 16, 4);
        glPopMatrix();

        // TUSUK KIRI
        glPushMatrix();
            glTranslatef(-0.3f, 0.0f, 0.0f);
            glRotatef(-15.0f, 0.0f, 1.0f, 0.0f);
            gluCylinder(q, 0.05f, 0.0f, 1.0f, 16, 4);
        glPopMatrix();

        // TUSUK KANAN
        glPushMatrix();
            glTranslatef(0.3f, 0.0f, 0.0f);
            glRotatef(15.0f, 0.0f, 1.0f, 0.0f);
            gluCylinder(q, 0.05f, 0.0f, 1.0f, 16, 4);

        glPopMatrix();
        glTranslatef(-0.45f, 0.0f, 0.0f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        glScalef(1.0f, 1.0f, 0.2f);
        gluCylinder(q, 0.08f, 0.08f, 4.5f, 16, 4);
    glPopMatrix();
}

void drawPot() {
    GLUquadric* q = gluNewQuadric();

    glPushMatrix();
        glTranslatef(-19.0f, 0.0f, 0.0f); // posisi pot (ubah sesuai kebutuhan)
        glColor3f(220.6f, 0.0f, 0.0f);    // warna coklat tanah liat
        glScalef(0.5f, 0.5f, 0.5f);

        // BADAN POT (melebar ke atas)
        glPushMatrix();
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            gluCylinder(q, 0.6f, 1.0f, 1.2f, 32, 8);   // bawah kecil → atas besar
        glPopMatrix();

        // DASAR POT
        glPushMatrix();
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            gluDisk(q, 0.0f, 0.6f, 32, 1);
        glPopMatrix();

        // BIBIR POT (tebal melingkar)
        glPushMatrix();
            glTranslatef(0.0f, 1.2f, 0.0f);
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            glutSolidTorus(0.08f, 1.0f, 16, 32);
        glPopMatrix();

    glPopMatrix();

    glPushMatrix();
        // === POSISI BUNGA ===
        glTranslatef(-19.0f, 0.0f, 0.0f);

        // ====== BATANG ======
        glColor3f(0.0f, 0.6f, 0.0f);
        glPushMatrix();
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            gluCylinder(q, 0.05f, 0.05f, 2.0f, 16, 4);
        glPopMatrix();

        // pindah ke ujung batang (kepala bunga)
        glTranslatef(0.0f, 2.0f, 0.0f);

        // ====== TENGAH BUNGA ======
        glColor3f(1.0f, 1.0f, 0.0f);
        glutSolidSphere(0.2f, 20, 20);

        // ====== KELOPAK ======
        glColor3f(1.0f, 0.0f, 0.0f);

        for (int i = 0; i < 8; i++) {
            glPushMatrix();
                glRotatef(i * 45.0f, 0.0f, 1.0f, 0.0f);
                glTranslatef(0.4f, 0.0f, 0.0f);
                glScalef(0.6f, 0.3f, 0.2f);
                glutSolidSphere(0.4f, 16, 16);
            glPopMatrix();
        }

    glPopMatrix();
}

void drawPictureFrame() {
    float width  = 4.0f;   
    float height = 3.0f;   
    float thick  = 0.2f;   

    //walp 1
    glPushMatrix();
        glTranslatef(-7.0f, 5.0f, -19.9f);
        glColor3f(0.5f, 0.3f, 0.1f); 

        glPushMatrix();
            glScalef(width, height, thick);
            glutSolidCube(1.0f);
        glPopMatrix();

        glPushMatrix();
            glColor3f(1.0f, 1.0f, 1.0f);  
            glTranslatef(0.0f, 0.0f, 0.11f); 
            glScalef(width * 0.75f, height * 0.75f, 0.01f);
            glutSolidCube(1.0f);
        glPopMatrix();

    glPopMatrix();
    //walp 2
    glPushMatrix();
        glTranslatef(7.0f, 5.0f, -19.9f);
        glColor3f(0.5f, 0.3f, 0.1f); 

        glPushMatrix();
            glScalef(width, height, thick);
            glutSolidCube(1.0f);
        glPopMatrix();

        glPushMatrix();
            glColor3f(1.0f, 1.0f, 1.0f);  
            glTranslatef(0.0f, 0.0f, 0.11f); 
            glScalef(width * 0.75f, height * 0.75f, 0.01f);
            glutSolidCube(1.0f);
        glPopMatrix();

    glPopMatrix();
    //wal 3
    glPushMatrix();
        glTranslatef(7.0f, 5.0f, 19.9f);
        glColor3f(0.5f, 0.3f, 0.1f); 
        glRotatef(180.0f, 0.0f, 0.0f, 0.0f);
        
        glPushMatrix();
        glScalef(width, height, thick);
        glutSolidCube(1.0f);
        glPopMatrix();
        
        glPushMatrix();
        glColor3f(1.0f, 1.0f, 1.0f);  
        glTranslatef(0.0f, 0.0f, 0.11f); 
        glScalef(width * 0.75f, height * 0.75f, 0.01f);
        glutSolidCube(1.0f);
        glPopMatrix();
        
        glPopMatrix();
        //walp 4
        glPushMatrix();
        glTranslatef(-7.0f, 5.0f, 19.9f);
        glColor3f(0.5f, 0.3f, 0.1f); 
        glRotatef(180.0f, 0.0f, 0.0f, 0.0f);

        glPushMatrix();
            glScalef(width, height, thick);
            glutSolidCube(1.0f);
        glPopMatrix();

        glPushMatrix();
            glColor3f(1.0f, 1.0f, 1.0f);  
            glTranslatef(0.0f, 0.0f, 0.11f); 
            glScalef(width * 0.75f, height * 0.75f, 0.01f);
            glutSolidCube(1.0f);
        glPopMatrix();

    glPopMatrix();
}

// === FUNGSI BARU: MENGGAMBAR KATANA & MUSEUM DISPLAY ===
void drawMuseumKatana() {
    // Simpan matrix saat ini
    glPushMatrix();
    
    // Pindahkan ke POJOK ruangan (misal: -20, 0, -20)
    glTranslatef(-10.0f, 0.0f, -10.0f);
    // Putar agar menghadap ke tengah ruangan
    glRotatef(45.0f, 0.0f, 1.0f, 0.0f); 

    glPushMatrix();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
        glColor4f(0.6f, 0.9f, 1.0f, 0.25f);  // Abu-abu gelap (Batu/Marmer)
        glTranslatef(0.0f, 0.0f, 0.0f); // Naikkan setengah tinggi podium
        glScalef(7.0f, 10.0f, 6.7f);     // Ukuran podium
        glutSolidCube(1.0f);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopMatrix();   


    glPushMatrix();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
        glColor4f(0.6f, 0.9f, 1.0f, 0.25f);  // Abu-abu gelap (Batu/Marmer)
        glTranslatef(0.0f, 0.0f, 0.0f); // Naikkan setengah tinggi podium
        glScalef(6.7f, 10.0f, 7.0f);     // Ukuran podium
        glutSolidCube(1.0f);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopMatrix();   


    glPushMatrix();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
        glColor4f(0.6f, 0.9f, 1.0f, 0.25f);  // Abu-abu gelap (Batu/Marmer)
        glTranslatef(0.0f, 0.0f, 0.0f); // Naikkan setengah tinggi podium
        glScalef(6.7f, 10.0f, 6.7f);     // Ukuran podium
        glutSolidCube(1.0f);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopMatrix();   

    glPushMatrix();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
        glColor4f(0.6f, 0.9f, 1.0f, 0.25f); // Abu-abu gelap (Batu/Marmer)
        glTranslatef(0.0f, 0.0f, 0.0f); // Naikkan setengah tinggi podium
        glScalef(7.0f, 10.0f, 7.0f);     // Ukuran podium
        glutSolidCube(1.0f);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    glPopMatrix();   

    glPushMatrix();
        glColor3f(0.0f, 0.0f, 0.0f); // Abu-abu gelap (Batu/Marmer)
        glTranslatef(0.0f, 5.0f, 0.0f); // Naikkan setengah tinggi podium
        glScalef(7.0f, -0.2f, 7.0f);     // Ukuran podium
        glutSolidCube(1.0f);
    glPopMatrix();   

    glPushMatrix();
        glColor3f(0.0f, 0.0f, 0.0f); // Abu-abu gelap (Batu/Marmer)
        glTranslatef(0.0f, 0.0f, 0.0f); // Naikkan setengah tinggi podium
        glScalef(7.0f, 0.2f, 7.0f);     // Ukuran podium
        glutSolidCube(1.0f);
    glPopMatrix();

    // 1. Gambar Podium (Alas Museum)
    glPushMatrix();
        glColor3f(0.2f, 0.2f, 0.2f); // Abu-abu gelap (Batu/Marmer)
        glTranslatef(0.0f, 1.0f, 0.0f); // Naikkan setengah tinggi podium
        glScalef(2.0f, 2.0f, 2.0f);     // Ukuran podium
        glutSolidCube(1.0f);
    glPopMatrix();

    // 2. Gambar Penyangga Kayu (Sword Stand)
    glPushMatrix();
        glTranslatef(0.0f, 2.0f, 0.0f); // Di atas podium
        
        // Kaki penyangga kiri
        glPushMatrix();
            glColor3f(0.4f, 0.2f, 0.0f); // Coklat Kayu
            glTranslatef(-0.5f, 0.3f, 0.0f);
            glScalef(0.1f, 0.6f, 0.3f);
            glutSolidCube(1.0f);
        glPopMatrix();

        // Kaki penyangga kanan
        glPushMatrix();
            glColor3f(0.4f, 0.2f, 0.0f);
            glTranslatef(0.5f, 0.3f, 0.0f);
            glScalef(0.1f, 0.6f, 0.3f);
            glutSolidCube(1.0f);
        glPopMatrix();
    glPopMatrix();

    // 3. Gambar Katana
    glPushMatrix();
        glTranslatef(0.0f, 2.5f, 0.0f); // Posisi pedang di atas penyangga
        glRotatef(5.0f, 0.0f, 0.0f, 1.0f); // Sedikit miring biar estetik

        // Bilah Pedang (Blade) - Logam Mengkilap
        glPushMatrix();
             // Set material agar sangat mengkilap khusus untuk pedang
            GLfloat silver_spec[] = {1.0f, 1.0f, 1.0f, 1.0f};
            GLfloat silver_shine[] = {100.0f};
            glMaterialfv(GL_FRONT, GL_SPECULAR, silver_spec);
            glMaterialfv(GL_FRONT, GL_SHININESS, silver_shine);

            glColor3f(0.9f, 0.9f, 0.95f); // Putih keperakan
            glScalef(4.0f, 0.05f, 0.1f);  // Pipih dan panjang
            glutSolidCube(1.0f);
        glPopMatrix();

        // Reset Material ke standar (agar objek lain tidak ikut super mengkilap)
        if (isShiny) {
             GLfloat mat_def[] = {1.0f, 1.0f, 1.0f, 1.0f};
             GLfloat shine_def[] = {50.0f};
             glMaterialfv(GL_FRONT, GL_SPECULAR, mat_def);
             glMaterialfv(GL_FRONT, GL_SHININESS, shine_def);
        }

        // Gagang (Tsuka)
        glPushMatrix();
            glColor3f(0.6f, 0.0f, 0.0f); // Merah
            glTranslatef(2.3f, 0.0f, 0.0f); // Geser ke ujung bilah
            glScalef(1.2f, 0.08f, 0.12f);
            glutSolidCube(1.0f);
        glPopMatrix();

        // Pelindung (Tsuba)
        glPushMatrix();
            glColor3f(1.0f, 0.8f, 0.0f); // Emas
            glTranslatef(1.8f, 0.0f, 0.0f); // Antara bilah dan gagang
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f); // Putar piringan
            glutSolidTorus(0.02, 0.15, 10, 20);
        glPopMatrix();

    glPopMatrix();

    glPopMatrix(); // Pop matrix utama drawMuseumKatana
}

void drawLightSource() {
    if (!lightingEnabled) return;

    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(0.0f, 5.0f, 0.0f);

    if (isDirectional) glColor3f(1.0f, 1.0f, 0.0f);
    else glColor3f(1.0f, 1.0f, 1.0f);

    if (isSpotlight) glutWireSphere(0.2, 10, 10);
    else glutSolidSphere(0.15, 20, 20);

    glPopMatrix();
    if (lightingEnabled) glEnable(GL_LIGHTING);
}

void drawFloor() {
    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
        glVertex3f(-27.0f, 0.0f, -27.0f);
        glVertex3f(-27.0f, 0.0f, 27.0f);
        glVertex3f(27.0f, 0.0f, 27.0f);
        glVertex3f(27.0f, 0.0f, -27.0f);
    glEnd();

    glDisable(GL_LIGHTING);
    glColor3f(0.3f, 0.3f, 0.35f);
    glBegin(GL_LINES);
    for (float i = -20.0f; i <= 20.0f; i += 1.0f) {
        glVertex3f(i, 0.01f, -20.0f); glVertex3f(i, 0.01f, 20.0f);
        glVertex3f(-20.0f, 0.01f, i); glVertex3f(20.0f, 0.01f, i);
    }
    glEnd();
    if (lightingEnabled) glEnable(GL_LIGHTING);
}

void drawWalls() {
    float size = 20.0f;
    float height = 9.0f;

    glColor3ub(92, 51, 23);

    // belakang
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal lighting
        glVertex3f(-size, 0, -size);
        glVertex3f( size, 0, -size);
        glVertex3f( size, height, -size);
        glVertex3f(-size, height, -size);
    glEnd();

    // depan
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f(-size, 0, size);
        glVertex3f( size, 0, size);
        glVertex3f( size, height, size);
        glVertex3f(-size, height, size);
    glEnd();

    // kiri
    glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(-size, 0, -size);
        glVertex3f(-size, 0,  size);
        glVertex3f(-size, height,  size);
        glVertex3f(-size, height, -size);
    glEnd();

    // kanan
    glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(size, 0, -size);
        glVertex3f(size, 0,  size);
        glVertex3f(size, height,  size);
        glVertex3f(size, height, -size);
    glEnd();
}

void drawAtap() {
    glBegin(GL_QUADS);
        glColor3ub(101, 67, 33);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-27.0f, 9.0f, -27.0f);
        glVertex3f(-27.0f, 9.0f, 27.0f);
        glVertex3f(27.0f, 9.0f, 27.0f);
        glVertex3f(27.0f, 9.0f, -27.0f);
    glEnd();

    glDisable(GL_LIGHTING);
    glColor3f(0.3f, 0.3f, 0.35f);
    glBegin(GL_LINES);
    for (float i = -10.0f; i <= 10.0f; i += 1.0f) {
        glVertex3f(i, 0.01f, -10.0f);
        glVertex3f(i, 0.01f, 10.0f);
        glVertex3f(-10.0f, 0.01f, i);
        glVertex3f(10.0f, 0.01f, i);
    }
    glEnd();
    if (lightingEnabled) glEnable(GL_LIGHTING);
}

// fungsi kontrol kamera dan input
void updateCamera() {
    float yawRad = cameraYaw * PI / 180.0f;
    float pitchRad = cameraPitch * PI / 180.0f;
    float forwardX = sin(yawRad) * cos(pitchRad);
    float forwardY = -sin(pitchRad);
    float forwardZ = -cos(yawRad) * cos(pitchRad);
    float rightX = sin(yawRad + PI/2);
    float rightZ = -cos(yawRad + PI/2);

    if (keys['w'] || keys['W']) {
        cameraPosX += forwardX * MOVE_SPEED;
        cameraPosY += forwardY * MOVE_SPEED;
        cameraPosZ += forwardZ * MOVE_SPEED;
    }
    if (keys['s'] || keys['S']) {
        cameraPosX -= forwardX * MOVE_SPEED;
        cameraPosY -= forwardY * MOVE_SPEED;
        cameraPosZ -= forwardZ * MOVE_SPEED;
    }
    if (keys['a'] || keys['A']) {
        cameraPosX -= rightX * MOVE_SPEED;
        cameraPosZ -= rightZ * MOVE_SPEED;
    }
    if (keys['d'] || keys['D']) {
        cameraPosX += rightX * MOVE_SPEED;
        cameraPosZ += rightZ * MOVE_SPEED;
    }
    if (keys[' ']) cameraPosY += MOVE_SPEED;
}

// fungsi utama GLUT
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)windowWidth / windowHeight, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float yawRad = cameraYaw * PI / 180.0f;
    float pitchRad = cameraPitch * PI / 180.0f;
    float lookX = cameraPosX + sin(yawRad) * cos(pitchRad);
    float lookY = cameraPosY - sin(pitchRad);
    float lookZ = cameraPosZ - cos(yawRad) * cos(pitchRad);

    angle1 += 1.1f; //kecepatan muter
    if (angle1 > 2.0f) angle1 -= 360.0f;

    gluLookAt(cameraPosX, cameraPosY, cameraPosZ, lookX, lookY, lookZ, 0.0f, 1.0f, 0.0f);

    updateLightingLogic();

    drawFloor();
    drawWalls();
    drawAtap();
    drawRezaArea();
    drawOpikArea();
    drawMuseumKatana(); 
    drawPot();
    drawPictureFrame();
    drawAndreArea();
    drawLightSource();

    glutSwapBuffers();
}

// ---------------------------------- fungsi kontrol input (MOUSE & KEYBOARD TETAP SAMA)
void keyboard(unsigned char key, int x, int y) {
    keys[key] = true;
    if (key == 27) exit(0);
    if (key == 'l' || key == 'L') lightingEnabled = !lightingEnabled;

    if (key == '1') lightMode = 1;
    if (key == '2') lightMode = 2;
    if (key == '3') lightMode = 3;
    if (key == '4') lightMode = 4;
    
    if (key == 'y' || key == 'Y') isDirectional = !isDirectional;
    if (key == 'h' || key == 'H') isSpotlight = !isSpotlight;
    
    if (key == 'j' || key == 'J') {
        spotCutoff -= 2.0f;
        if (spotCutoff < 0) spotCutoff = 0;
    }
    if (key == 'k' || key == 'K') {
        spotCutoff += 2.0f;
        if (spotCutoff > 90) spotCutoff = 90;
    }
    if (key == 'n' || key == 'N') linearAttenuation += 0.05f;
    if (key == 'm' || key == 'M') {
        linearAttenuation -= 0.05f;
        if (linearAttenuation < 0) linearAttenuation = 0;
    }
    if (key == 'i' || key == 'I') isShiny = !isShiny;
}

void keyboardUp(unsigned char key, int x, int y) {
    keys[key] = false;
}

void specialKey(int key, int x, int y) {
    if (key == GLUT_KEY_CTRL_L || key == GLUT_KEY_CTRL_R) {
        keys[key] = true;
    }
}

void specialKeyUp(int key, int x, int y) {
    if (key == GLUT_KEY_CTRL_L || key == GLUT_KEY_CTRL_R) {
        keys[key] = false;
    }
}

void mouseMotion(int x, int y) {
    int centerX = windowWidth / 2;
    int centerY = windowHeight / 2;
    if (x == centerX && y == centerY) return;
    
    float deltaX = (x - centerX) * MOUSE_SENSITIVITY * 50.0f;
    float deltaY = (y - centerY) * MOUSE_SENSITIVITY * 50.0f;
    
    cameraYaw += deltaX;
    cameraPitch += deltaY;
    
    if (cameraPitch > 89.0f) cameraPitch = 89.0f;
    if (cameraPitch < -89.0f) cameraPitch = -89.0f;
    
    glutWarpPointer(centerX, centerY);
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        mouseActive = true;
        glutSetCursor(GLUT_CURSOR_NONE);
        glutWarpPointer(windowWidth/2, windowHeight/2);
        lastMouseX = windowWidth/2;
        lastMouseY = windowHeight/2;
    }
}

void idle() {
    updateCamera();
    glutPostRedisplay();
}

void reshape(int w, int h) {
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Museum Katana - Pencahayaan Lanjutan");
    glutFullScreen();

    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    initLighting();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialKey);
    glutSpecialUpFunc(specialKeyUp);
    glutPassiveMotionFunc(mouseMotion);
    glutMotionFunc(mouseMotion);
    glutMouseFunc(mouse);
    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}