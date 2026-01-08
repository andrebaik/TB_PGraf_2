#include <GL/freeglut.h>
#include <cmath>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <GL/gl.h>

// ---------------------------------- global variabel
const float PI = 3.14159265f;
const float MOVE_SPEED = 0.090f;
const float MOUSE_SENSITIVITY = 0.002f;
float cameraPosX = 0.0f, cameraPosY = 3.0f, cameraPosZ = 8.0f;
float cameraYaw = 0.0f, cameraPitch = -20.0f;
int lastMouseX = 0, lastMouseY = 0;
bool mouseActive = false;
bool keys[256] = {false};
int windowWidth = 1200, windowHeight = 800;
bool lightingEnabled = true;
int lightMode = 1;
bool isDirectional = false;
bool isSpotlight = false;
float spotCutoff = 45.0f;
float spotExponent = 2.0f;
float linearAttenuation = 0.0f;
bool isShiny = true;

// Variabel untuk pepohonan
struct Tree {
    float x, z;
    float height;
    float trunkWidth;
    float canopyWidth;
    float canopyHeight;
    int type; // 0: normal tree, 1: pine tree
};

std::vector<Tree> trees;

// Variabel untuk kolam
float waterAnimationTime = 0.0f;
float fishPositions[3][3]; // Posisi untuk 3 ikan
float fishDirections[3][3]; // Arah gerakan ikan

// Material untuk kolam
GLfloat waterAmbient[] = {0.0f, 0.1f, 0.2f, 0.7f};
GLfloat waterDiffuse[] = {0.0f, 0.3f, 0.5f, 0.7f};
GLfloat waterSpecular[] = {0.5f, 0.5f, 0.5f, 0.7f};

GLfloat stoneAmbient[] = {0.3f, 0.3f, 0.3f, 1.0f};
GLfloat stoneDiffuse[] = {0.5f, 0.5f, 0.5f, 1.0f};
GLfloat stoneSpecular[] = {0.1f, 0.1f, 0.1f, 1.0f};

GLfloat pondSandAmbient[] = {0.4f, 0.35f, 0.2f, 1.0f};
GLfloat pondSandDiffuse[] = {0.6f, 0.55f, 0.4f, 1.0f};
GLfloat pondSandSpecular[] = {0.1f, 0.1f, 0.1f, 1.0f};

GLfloat lilyPadAmbient[] = {0.1f, 0.5f, 0.1f, 1.0f};
GLfloat lilyPadDiffuse[] = {0.2f, 0.8f, 0.2f, 1.0f};
GLfloat lilyPadSpecular[] = {0.1f, 0.1f, 0.1f, 1.0f};

// ---------------------------------- inisialisasi
void initTrees() {
    srand(time(0));
    for (int i = 0; i < 20; i++) { // Kurangi jumlah pohon agar ada ruang untuk kolam
        Tree tree;
        tree.x = -9.0f + static_cast<float>(rand()) / RAND_MAX * 18.0f;
        tree.z = -9.0f + static_cast<float>(rand()) / RAND_MAX * 18.0f;
        
        // Pastikan pohon tidak terlalu dekat dengan area kolam dan kursi
        while ((abs(tree.x + 6.0f) < 4.0f && abs(tree.z - 2.0f) < 4.0f) || // Hindari area kolam
               (abs(tree.x + 4.0f) < 3.0f && abs(tree.z - 4.0f) < 3.0f) || // Hindari area kursi
               (abs(tree.x) < 3.0f && abs(tree.z) < 3.0f)) {
            tree.x = -9.0f + static_cast<float>(rand()) / RAND_MAX * 18.0f;
            tree.z = -9.0f + static_cast<float>(rand()) / RAND_MAX * 18.0f;
        }
        
        tree.height = 3.0f + static_cast<float>(rand()) / RAND_MAX * 4.0f;
        tree.trunkWidth = 0.2f + static_cast<float>(rand()) / RAND_MAX * 0.2f;
        tree.canopyWidth = 1.5f + static_cast<float>(rand()) / RAND_MAX * 1.5f;
        tree.canopyHeight = 2.0f + static_cast<float>(rand()) / RAND_MAX * 2.0f;
        tree.type = rand() % 2;
        trees.push_back(tree);
    }
    
    // Inisialisasi posisi ikan acak di kolam
    for (int i = 0; i < 3; i++) {
        fishPositions[i][0] = -0.5f + static_cast<float>(rand()) / RAND_MAX * 1.0f;
        fishPositions[i][1] = 0.1f;
        fishPositions[i][2] = -0.5f + static_cast<float>(rand()) / RAND_MAX * 1.0f;
        
        fishDirections[i][0] = (static_cast<float>(rand()) / RAND_MAX - 0.5f) * 0.01f;
        fishDirections[i][1] = 0.0f;
        fishDirections[i][2] = (static_cast<float>(rand()) / RAND_MAX - 0.5f) * 0.01f;
    }
}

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

// ---------------------------------- fungsi objek dan tampilan

// 1. Lampu Taman yang lebih sederhana
void drawGardenLamp() {
    glPushMatrix();
    glTranslatef(6.0f, 0.0f, 6.0f); // Posisi lampu taman
    
    // Tiang lampu
    glColor3f(0.4f, 0.4f, 0.4f); // Abu-abu
    glPushMatrix();
    glTranslatef(0.0f, 2.0f, 0.0f);
    glScalef(0.08f, 4.0f, 0.08f);
    glutSolidCube(1.0f); // Tiang utama
    glPopMatrix();
    
    // Kepala lampu (lebih sederhana)
    if (lightingEnabled) {
        GLfloat lamp_emission[] = {0.9f, 0.9f, 0.7f, 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, lamp_emission);
    }
    
    glColor3f(1.0f, 1.0f, 0.8f); // Kuning muda untuk lampu
    glPushMatrix();
    glTranslatef(0.0f, 4.0f, 0.0f);
    glutSolidSphere(0.3f, 12, 12); // Bola lampu
    glPopMatrix();
    
    if (lightingEnabled) {
        GLfloat no_emission[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, no_emission);
    }
    
    glPopMatrix();
}

// Tambahkan lampu kedua di sisi lain
void drawSecondGardenLamp() {
    glPushMatrix();
    glTranslatef(-6.0f, 0.0f, -6.0f); // Posisi lampu taman kedua
    
    // Tiang lampu
    glColor3f(0.4f, 0.4f, 0.4f);
    glPushMatrix();
    glTranslatef(0.0f, 2.0f, 0.0f);
    glScalef(0.08f, 4.0f, 0.08f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Kepala lampu
    if (lightingEnabled) {
        GLfloat lamp_emission[] = {0.9f, 0.9f, 0.7f, 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, lamp_emission);
    }
    
    glColor3f(1.0f, 1.0f, 0.8f);
    glPushMatrix();
    glTranslatef(0.0f, 4.0f, 0.0f);
    glutSolidSphere(0.3f, 12, 12);
    glPopMatrix();
    
    if (lightingEnabled) {
        GLfloat no_emission[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, no_emission);
    }
    
    glPopMatrix();
}

// 2. Pohon dengan daun kecil-kecil
void drawTree(float x, float z, float height, float trunkWidth, float canopyWidth, float canopyHeight, int type) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    
    // Batang pohon
    glColor3f(0.35f, 0.25f, 0.15f); // Coklat kayu
    glPushMatrix();
    glTranslatef(0.0f, height * 0.4f, 0.0f);
    glScalef(trunkWidth, height * 0.8f, trunkWidth);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    if (type == 0) {
        // Pohon biasa dengan daun kecil-kecil
        glColor3f(0.2f, 0.6f, 0.2f); // Hijau segar
        
        // Buat daun sebagai beberapa sphere kecil yang bertumpuk
        int leafLayers = 5;
        for (int layer = 0; layer < leafLayers; layer++) {
            float layerHeight = height * 0.8f + (layer * canopyHeight / leafLayers);
            float layerWidth = canopyWidth * (1.0f - layer * 0.15f);
            
            // Buat beberapa sphere kecil untuk setiap layer
            int spheresPerLayer = 8;
            for (int i = 0; i < spheresPerLayer; i++) {
                float angle = 2 * PI * i / spheresPerLayer;
                float offsetX = cos(angle) * layerWidth * 0.7f;
                float offsetZ = sin(angle) * layerWidth * 0.7f;
                
                glPushMatrix();
                glTranslatef(offsetX, layerHeight, offsetZ);
                glutSolidSphere(layerWidth * 0.25f, 8, 8);
                glPopMatrix();
            }
            
            // Sphere utama di tengah
            glPushMatrix();
            glTranslatef(0.0f, layerHeight, 0.0f);
            glutSolidSphere(layerWidth * 0.3f, 10, 10);
            glPopMatrix();
        }
    } else {
        // Pohon pinus
        glColor3f(0.1f, 0.4f, 0.1f); // Hijau tua untuk pinus
        
        // Buat bentuk kerucut untuk pinus
        int coneLayers = 4;
        for (int layer = 0; layer < coneLayers; layer++) {
            float layerHeight = height * 0.7f + (layer * canopyHeight * 0.6f);
            float layerWidth = canopyWidth * (1.0f - layer * 0.2f);
            
            glPushMatrix();
            glTranslatef(0.0f, layerHeight, 0.0f);
            glRotatef(-90, 1.0f, 0.0f, 0.0f);
            glutSolidCone(layerWidth, canopyHeight * 0.5f, 8, 3);
            glPopMatrix();
        }
    }
    
    glPopMatrix();
}

// 3. Kursi Taman dengan desain sederhana
void drawGardenBench() {
    glPushMatrix();
    glTranslatef(-4.0f, 0.0f, 4.0f); // Posisi kursi di taman
    glRotatef(30, 0.0f, 1.0f, 0.0f);
    
    // Material kayu untuk kursi taman
    glColor3f(0.6f, 0.4f, 0.2f); // Warna kayu taman
    
    // Dudukan kursi (dari beberapa papan)
    for (int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef(-0.6f + i * 0.3f, 0.45f, 0.0f);
        glScalef(0.25f, 0.05f, 0.8f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }
    
    // Sandaran kursi
    for (int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef(-0.6f + i * 0.3f, 0.8f, -0.35f);
        glScalef(0.25f, 0.3f, 0.05f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }
    
    // Kaki kursi
    glColor3f(0.5f, 0.35f, 0.15f); // Warna lebih gelap untuk kaki
    
    // Kaki depan kiri
    glPushMatrix();
    glTranslatef(-0.7f, 0.2f, 0.3f);
    glScalef(0.07f, 0.4f, 0.07f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Kaki depan kanan
    glPushMatrix();
    glTranslatef(0.7f, 0.2f, 0.3f);
    glScalef(0.07f, 0.4f, 0.07f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Kaki belakang kiri
    glPushMatrix();
    glTranslatef(-0.7f, 0.2f, -0.3f);
    glScalef(0.07f, 0.4f, 0.07f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Kaki belakang kanan
    glPushMatrix();
    glTranslatef(0.7f, 0.2f, -0.3f);
    glScalef(0.07f, 0.4f, 0.07f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Penyangga melintang
    glPushMatrix();
    glTranslatef(0.0f, 0.35f, 0.3f);
    glScalef(1.3f, 0.04f, 0.04f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(0.0f, 0.35f, -0.3f);
    glScalef(1.3f, 0.04f, 0.04f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    glPopMatrix();
}

// Tambah meja kecil dekat kursi
void drawGardenTable() {
    glPushMatrix();
    glTranslatef(-3.0f, 0.0f, 3.0f);
    
    // Top table
    glColor3f(0.6f, 0.4f, 0.2f);
    glPushMatrix();
    glTranslatef(0.0f, 0.8f, 0.0f);
    glScalef(0.8f, 0.05f, 0.8f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Kaki meja
    glColor3f(0.5f, 0.35f, 0.15f);
    for (int i = -1; i <= 1; i += 2) {
        for (int j = -1; j <= 1; j += 2) {
            glPushMatrix();
            glTranslatef(i * 0.3f, 0.4f, j * 0.3f);
            glScalef(0.06f, 0.8f, 0.06f);
            glutSolidCube(1.0f);
            glPopMatrix();
        }
    }
    
    glPopMatrix();
}

// Fungsi untuk menggambar ikan
void drawFish(float x, float y, float z, float size, int fishType) {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    // Warna ikan berdasarkan jenis
    if (fishType == 0) {
        glColor3f(1.0f, 0.5f, 0.0f); // Ikan koi oranye
    } else if (fishType == 1) {
        glColor3f(1.0f, 0.2f, 0.2f); // Ikan koi merah
    } else {
        glColor3f(0.8f, 0.8f, 0.8f); // Ikan silver
    }
    
    // Badan ikan
    glPushMatrix();
    glScalef(0.6f * size, 0.3f * size, 0.15f * size);
    glutSolidSphere(0.2f, 10, 10);
    glPopMatrix();
    
    // Ekor ikan
    glPushMatrix();
    glTranslatef(-0.12f * size, 0.0f, 0.0f);
    glRotatef(-90, 0.0f, 1.0f, 0.0f);
    glutSolidCone(0.08f * size, 0.1f * size, 8, 3);
    glPopMatrix();
    
    // Mata ikan
    glColor3f(0.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(0.08f * size, 0.02f * size, 0.03f * size);
    glutSolidSphere(0.015f * size, 5, 5);
    glPopMatrix();
    
    glPopMatrix();
}

// Fungsi untuk menggambar lilypad (daun teratai)
void drawLilyPad(float x, float y, float z, float size, float rotation) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotation, 0.0f, 1.0f, 0.0f);
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, lilyPadAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, lilyPadDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, lilyPadSpecular);
    
    glColor3f(0.1f, 0.6f, 0.1f); // Hijau daun
    
    // Gambar lilypad sebagai elips
    glPushMatrix();
    glScalef(1.0f, 0.1f, 0.7f);
    glutSolidSphere(0.4f * size, 15, 15);
    glPopMatrix();
    
    glPopMatrix();
}

// 4. Kolam Taman di depan kursi
void drawGardenPond() {
    glPushMatrix();
    // Posisi kolam di depan kursi (kursi di -4,0,4, menghadap ke arah rotasi 30 derajat)
    // Jadi kolam ditempatkan sedikit di depan dan samping kursi
    glTranslatef(-6.0f, 0.0f, 2.0f); // Posisi kolam di depan kursi
    
    // 1. Dasar kolam (cekung)
    glMaterialfv(GL_FRONT, GL_AMBIENT, pondSandAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, pondSandDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, pondSandSpecular);
    
    glColor3f(0.5f, 0.45f, 0.3f); // Warna pasir kolam
    glPushMatrix();
    glTranslatef(0.0f, -0.2f, 0.0f); // Turunkan sedikit untuk efek cekung
    glScalef(2.5f, 0.3f, 1.8f); // Bentuk oval
    glutSolidSphere(1.0f, 20, 20);
    glPopMatrix();
    
    // 2. Tepian kolam (batu-batu)
    glMaterialfv(GL_FRONT, GL_AMBIENT, stoneAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, stoneDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, stoneSpecular);
    
    glColor3f(0.4f, 0.4f, 0.4f); // Warna batu abu-abu
    
    // Gambar batu-batu di sekeliling kolam
    int stoneCount = 16;
    for (int i = 0; i < stoneCount; i++) {
        float angle = 2.0f * PI * i / stoneCount;
        float radius = 1.3f;
        float variation = 0.2f * sin(i * 1.5f);
        
        glPushMatrix();
        glTranslatef(cos(angle) * (radius + variation), 
                     0.0f, 
                     sin(angle) * (radius * 0.7f + variation));
        glutSolidSphere(0.15f + 0.05f * sin(i * 2.0f), 8, 8);
        glPopMatrix();
    }
    
    // 3. Air kolam (dengan efek transparansi)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, waterAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, waterDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, waterSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, 100.0f);
    
    // Efek gelombang air
    float waveHeight = sin(waterAnimationTime * 3.0f) * 0.02f;
    
    glColor4f(0.0f, 0.4f, 0.7f, 0.6f); // Warna biru air dengan transparansi
    
    glPushMatrix();
    glTranslatef(0.0f, 0.01f + waveHeight, 0.0f); // Sedikit di atas dasar
    
    // Gambar permukaan air sebagai elips dengan gelombang
    int segments = 30;
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f); // Pusat
    
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * PI * i / segments;
        float x = cos(angle) * 1.2f;
        float z = sin(angle) * 0.9f;
        
        // Tambahkan efek gelombang kecil
        float ripple = sin(waterAnimationTime * 2.0f + angle * 3.0f) * 0.01f;
        glVertex3f(x, ripple, z);
    }
    glEnd();
    
    glPopMatrix();
    glDisable(GL_BLEND);
    
    // 4. Lilypad (daun teratai)
    drawLilyPad(0.5f, 0.05f, 0.3f, 0.8f, waterAnimationTime * 20.0f);
    drawLilyPad(-0.4f, 0.05f, -0.2f, 1.0f, waterAnimationTime * 25.0f + 30.0f);
    drawLilyPad(0.2f, 0.05f, -0.4f, 0.7f, waterAnimationTime * 30.0f + 60.0f);
    
    // 5. Ikan-ikan di kolam
    for (int i = 0; i < 3; i++) {
        drawFish(fishPositions[i][0], 0.05f, fishPositions[i][2], 
                0.8f + 0.2f * sin(waterAnimationTime + i), i);
    }
    
    // 6. Tanaman air di tepi kolam
    glColor3f(0.1f, 0.5f, 0.2f);
    for (int i = 0; i < 8; i++) {
        float angle = 2.0f * PI * i / 8;
        float x = cos(angle) * 1.1f;
        float z = sin(angle) * 0.8f;
        
        glPushMatrix();
        glTranslatef(x, 0.0f, z);
        
        // Batang tanaman
        glPushMatrix();
        glTranslatef(0.0f, 0.25f, 0.0f);
        glScalef(0.03f, 0.5f, 0.03f);
        glutSolidCube(1.0f);
        glPopMatrix();
        
        // Daun tanaman
        glPushMatrix();
        glTranslatef(0.0f, 0.5f, 0.0f);
        glutSolidSphere(0.1f, 6, 6);
        glPopMatrix();
        
        glPopMatrix();
    }
    
    glPopMatrix();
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
    // Lantai utama dengan warna rumput hijau
    glBegin(GL_QUADS);
    glColor3f(0.1f, 0.6f, 0.1f); // Hijau rumput terang
    glVertex3f(-10.0f, 0.0f, -10.0f);
    glVertex3f(-10.0f, 0.0f, 10.0f);
    glVertex3f(10.0f, 0.0f, 10.0f);
    glVertex3f(10.0f, 0.0f, -10.0f);
    glEnd();

    // Tambahkan variasi warna untuk tampilan rumput yang lebih natural
    glDisable(GL_LIGHTING);
    
    // Tambahkan bintik-bintik rumput dengan warna berbeda
    srand(42); // Seed tetap untuk pola yang konsisten
    for (int i = 0; i < 100; i++) {
        float x = -9.5f + static_cast<float>(rand()) / RAND_MAX * 19.0f;
        float z = -9.5f + static_cast<float>(rand()) / RAND_MAX * 19.0f;
        
        // Hindari area kolam dan kursi
        if ((abs(x + 6.0f) < 2.0f && abs(z - 2.0f) < 1.5f) ||
            (abs(x + 4.0f) < 2.0f && abs(z - 4.0f) < 1.5f))
            continue;
        
        glColor3f(0.08f + static_cast<float>(rand()) / RAND_MAX * 0.1f,
                  0.5f + static_cast<float>(rand()) / RAND_MAX * 0.2f,
                  0.08f + static_cast<float>(rand()) / RAND_MAX * 0.1f);
        
        glBegin(GL_QUADS);
        glVertex3f(x, 0.01f, z);
        glVertex3f(x, 0.01f, z + 0.5f);
        glVertex3f(x + 0.5f, 0.01f, z + 0.5f);
        glVertex3f(x + 0.5f, 0.01f, z);
        glEnd();
    }
    
    // Gambar jalan setapak
    glColor3f(0.3f, 0.3f, 0.3f); // Warna jalan abu-abu
    glBegin(GL_QUADS);
    // Jalan memanjang dari kiri ke kanan
    glVertex3f(-10.0f, 0.02f, 0.0f);
    glVertex3f(-10.0f, 0.02f, 0.8f);
    glVertex3f(10.0f, 0.02f, 0.8f);
    glVertex3f(10.0f, 0.02f, 0.0f);
    
    // Jalan memanjang dari depan ke belakang
    glVertex3f(0.0f, 0.02f, -10.0f);
    glVertex3f(0.8f, 0.02f, -10.0f);
    glVertex3f(0.8f, 0.02f, 10.0f);
    glVertex3f(0.0f, 0.02f, 10.0f);
    glEnd();
    
    // Tambahkan garis putih di pinggir jalan
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    // Garis jalan horizontal
    glVertex3f(-10.0f, 0.03f, 0.0f); glVertex3f(10.0f, 0.03f, 0.0f);
    glVertex3f(-10.0f, 0.03f, 0.8f); glVertex3f(10.0f, 0.03f, 0.8f);
    // Garis jalan vertikal
    glVertex3f(0.0f, 0.03f, -10.0f); glVertex3f(0.0f, 0.03f, 10.0f);
    glVertex3f(0.8f, 0.03f, -10.0f); glVertex3f(0.8f, 0.03f, 10.0f);
    glEnd();
    glLineWidth(1.0f);
    
    if (lightingEnabled) glEnable(GL_LIGHTING);
}

// Tambahkan bunga-bunga kecil untuk dekorasi taman
void drawFlowers() {
    glDisable(GL_LIGHTING);
    
    // Tambahkan beberapa bunga di sekitar taman
    for (int i = 0; i < 25; i++) { // Kurangi jumlah bunga karena ada kolam
        float x = -9.0f + static_cast<float>(rand()) / RAND_MAX * 18.0f;
        float z = -9.0f + static_cast<float>(rand()) / RAND_MAX * 18.0f;
        
        // Pastikan bunga tidak di jalan, kolam, atau terlalu dekat objek besar
        if ((abs(x) < 1.0f && abs(z) < 1.0f) || 
            (x > -1.0f && x < 1.0f && z > -1.0f && z < 1.0f) ||
            (abs(x - 6.0f) < 1.0f && abs(z - 6.0f) < 1.0f) ||
            (abs(x + 6.0f) < 1.0f && abs(z + 6.0f) < 1.0f) ||
            (abs(x + 4.0f) < 2.0f && abs(z - 4.0f) < 2.0f) || // Hindari area kursi
            (abs(x + 6.0f) < 2.5f && abs(z - 2.0f) < 2.0f))   // Hindari area kolam
            continue;
        
        // Batang bunga
        glColor3f(0.0f, 0.5f, 0.0f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glVertex3f(x, 0.01f, z);
        glVertex3f(x, 0.2f, z);
        glEnd();
        
        // Kelopak bunga (warna acak)
        int flowerType = rand() % 3;
        if (flowerType == 0) glColor3f(1.0f, 0.0f, 0.0f); // Merah
        else if (flowerType == 1) glColor3f(1.0f, 1.0f, 0.0f); // Kuning
        else glColor3f(1.0f, 0.0f, 1.0f); // Ungu
        
        // Gambar bunga sebagai lingkaran kecil
        glPointSize(4.0f);
        glBegin(GL_POINTS);
        glVertex3f(x, 0.25f, z);
        glEnd();
    }
    
    glEnable(GL_LIGHTING);
}

// ---------------------------------- fungsi kontrol kamera dan input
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
    if (keys[GLUT_KEY_CTRL_L] || keys[GLUT_KEY_CTRL_R]) cameraPosY -= MOVE_SPEED;
}

// Fungsi untuk update animasi
void updateAnimation() {
    // Update waktu animasi air
    waterAnimationTime += 0.02f;
    
    // Update posisi ikan
    for (int i = 0; i < 3; i++) {
        fishPositions[i][0] += fishDirections[i][0];
        fishPositions[i][2] += fishDirections[i][2];
        
        // Jika ikan mendekati tepi kolam, ubah arah
        if (fishPositions[i][0] < -1.0f || fishPositions[i][0] > 1.0f) {
            fishDirections[i][0] *= -1;
        }
        if (fishPositions[i][2] < -0.8f || fishPositions[i][2] > 0.8f) {
            fishDirections[i][2] *= -1;
        }
        
        // Tambahkan sedikit variasi pada gerakan
        fishDirections[i][0] += (static_cast<float>(rand()) / RAND_MAX - 0.5f) * 0.002f;
        fishDirections[i][2] += (static_cast<float>(rand()) / RAND_MAX - 0.5f) * 0.002f;
        
        // Batasi kecepatan
        float speed = sqrt(fishDirections[i][0]*fishDirections[i][0] + 
                          fishDirections[i][2]*fishDirections[i][2]);
        if (speed > 0.02f) {
            fishDirections[i][0] *= 0.02f / speed;
            fishDirections[i][2] *= 0.02f / speed;
        }
    }
}

// ---------------------------------- fungsi utama GLUT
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

    gluLookAt(cameraPosX, cameraPosY, cameraPosZ, 
              lookX, lookY, lookZ, 
              0.0f, 1.0f, 0.0f);

    updateLightingLogic();

    drawFloor();
    drawGardenLamp();
    drawSecondGardenLamp();
    drawGardenBench();
    drawGardenTable();
    drawGardenPond(); // Tambahkan kolam taman
    
    // Gambar semua pohon
    for (const auto& tree : trees) {
        drawTree(tree.x, tree.z, tree.height, tree.trunkWidth, 
                tree.canopyWidth, tree.canopyHeight, tree.type);
    }
    
    drawFlowers();
    drawLightSource();

    glutSwapBuffers();
}

// ---------------------------------- fungsi kontrol kamera dan input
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
    
    // Tombol untuk mengubah waktu (siang/malam)
    if (key == 't' || key == 'T') {
        static bool isDay = true;
        isDay = !isDay;
        if (isDay) {
            glClearColor(0.6f, 0.8f, 1.0f, 1.0f); // Langit biru siang
        } else {
            glClearColor(0.05f, 0.05f, 0.1f, 1.0f); // Langit malam
        }
    }
    
    // Tombol untuk reset posisi ikan
    if (key == 'r' || key == 'R') {
        for (int i = 0; i < 3; i++) {
            fishPositions[i][0] = -0.5f + static_cast<float>(rand()) / RAND_MAX * 1.0f;
            fishPositions[i][1] = 0.1f;
            fishPositions[i][2] = -0.5f + static_cast<float>(rand()) / RAND_MAX * 1.0f;
        }
    }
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
    updateAnimation(); // Update animasi kolam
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
    glutCreateWindow("Taman Umum dengan Kolam dan Pencahayaan Lanjutan");
    glutFullScreen();

    glClearColor(0.6f, 0.8f, 1.0f, 1.0f); // Langit biru siang hari
    initLighting();
    initTrees();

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

    std::cout << "============================================\n";
    std::cout << "     TAMAN UMUM DENGAN KOLAM TAMAN\n";
    std::cout << "============================================\n";
    std::cout << "Kontrol:\n";
    std::cout << "WASD + Mouse: Kontrol kamera\n";
    std::cout << "Spasi/CTRL: Naik/turun\n";
    std::cout << "L: Toggle pencahayaan\n";
    std::cout << "1-4: Mode pencahayaan berbeda\n";
    std::cout << "Y: Toggle directional light\n";
    std::cout << "H: Toggle spotlight\n";
    std::cout << "J/K: Atur cutoff spotlight\n";
    std::cout << "N/M: Atur atenuasi linear\n";
    std::cout << "I: Toggle material shiny\n";
    std::cout << "T: Toggle siang/malam\n";
    std::cout << "R: Reset posisi ikan\n";
    std::cout << "ESC: Keluar\n";
    std::cout << "============================================\n";

    glutMainLoop();
    return 0;
}