#include<cstdio>

#include <GL/gl.h>

#include <GL/glut.h>

#include <math.h>



#define PI 3.14159265358979323846

// Animation and environment state
bool isNight = false;
bool isRaining = false;
GLfloat nightFactor = 0.0f;
GLfloat rainFactor = 0.0f;
GLfloat rainOffset = 0.0f;

GLfloat human1X = -0.27f, human1Dir =  1.0f;
GLfloat human2X =  0.12f, human2Dir = -1.0f;
GLfloat human3X =  0.57f, human3Dir =  1.0f;
GLfloat walkPhase = 0.0f;

GLfloat wheelAngle = 0.0f;
int wheelSpeed = 1; // Ferris wheel speed multiplier: -3x to +3x



// Outlined Circle

void circleLine(GLfloat x, GLfloat y, GLfloat radius)

{

    int i;

    int lineAmount = 180;

    GLfloat twicePi = 2.0f * PI;



    glBegin(GL_LINE_LOOP);



    for(i = 0; i < lineAmount; i++)

    {

        glVertex2f(

            x + (0.5f * radius * cos(i * twicePi / lineAmount)),

            y + (radius * sin(i * twicePi / lineAmount))

        );

    }



    glEnd();

}



// Filled Circle

void circleFill(GLfloat x, GLfloat y, GLfloat radius)

{

    int i;

    int triangleAmount = 180;

    GLfloat twicePi = 2.0f * PI;



    glBegin(GL_TRIANGLE_FAN);



    glVertex2f(x, y);



    for(i = 0; i <= triangleAmount; i++)

    {

        glVertex2f(

            x + (0.5f * radius * cos(i * twicePi / triangleAmount)),

            y + (radius * sin(i * twicePi / triangleAmount))

        );

    }



    glEnd();

}




// Draws a carnival visitor using the user's original Human 1 proportions.
// dx moves the person horizontally; scale changes the overall size.
void drawCarnivalHuman(GLfloat dx, GLfloat dy, GLfloat scale,
                       GLubyte shirtR, GLubyte shirtG, GLubyte shirtB,
                       int style)
{
    glPushMatrix();
    glTranslatef(dx, dy, 0.0f);
    glScalef(scale, scale, 1.0f);

    bool wearRaincoat = (style == 2 && rainFactor > 0.15f);
    bool holdUmbrella = (style != 2 && rainFactor > 0.10f);

    // Ground shadow
    glPushMatrix();
        glTranslatef(-0.300f, -0.665f, 0.0f);
        glScalef(2.4f, 0.40f, 1.0f);
        glColor4ub(170, 120, 70, 95);
        circleFill(0.0f, 0.0f, 0.042f);
    glPopMatrix();

    // Kid's raincoat hood (behind head)
    if (wearRaincoat) {
        glColor3ub(248, 188, 16);
        circleFill(-0.300f, -0.190f, 0.055f);
        glColor3ub(218, 152, 8);
        circleLine(-0.300f, -0.190f, 0.055f);
    }

    // Woman's tied-back hair bun (drawn behind head)
    if (style == 1) {
        glColor3ub(28, 22, 20);
        circleFill(-0.326f, -0.172f, 0.022f);
        glColor3ub(225, 65, 95);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
            glVertex2f(-0.317f, -0.160f);
            glVertex2f(-0.317f, -0.184f);
        glEnd();
        glLineWidth(1.0f);
    }

    // Ears (tucked inside hood when kid wears raincoat)
    if (!wearRaincoat) {
        glColor3ub(224, 168, 124);
        circleFill(-0.322f, -0.198f, 0.0085f);
        circleFill(-0.278f, -0.198f, 0.0085f);
    }

    // Head
    glColor3ub(235, 180, 136);
    circleFill(-0.300f, -0.195f, 0.044f);

    // Natural hair cap
    glColor3ub(28, 22, 20);
    glBegin(GL_POLYGON);
        glVertex2f(-0.323f, -0.185f);
        glVertex2f(-0.321f, -0.162f);
        glVertex2f(-0.311f, -0.150f);
        glVertex2f(-0.289f, -0.150f);
        glVertex2f(-0.279f, -0.162f);
        glVertex2f(-0.277f, -0.185f);
        glVertex2f(-0.286f, -0.174f);
        glVertex2f(-0.300f, -0.171f);
        glVertex2f(-0.314f, -0.174f);
    glEnd();

    // Kid's hood side rim framing the face
    if (wearRaincoat) {
        glColor3ub(252, 198, 24);
        glBegin(GL_QUADS);
            glVertex2f(-0.327f, -0.236f); glVertex2f(-0.319f, -0.236f); glVertex2f(-0.319f, -0.158f); glVertex2f(-0.327f, -0.158f);
            glVertex2f(-0.281f, -0.236f); glVertex2f(-0.273f, -0.236f); glVertex2f(-0.273f, -0.158f); glVertex2f(-0.281f, -0.158f);
        glEnd();
    }

    // Eyes, eyebrows, subtle smile
    glColor3ub(30, 24, 22);
    circleFill(-0.308f, -0.193f, 0.0045f);
    circleFill(-0.292f, -0.193f, 0.0045f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
        glVertex2f(-0.313f, -0.184f); glVertex2f(-0.304f, -0.183f);
        glVertex2f(-0.296f, -0.183f); glVertex2f(-0.287f, -0.184f);
    glEnd();
    glColor3ub(165, 82, 72);
    glBegin(GL_LINE_STRIP);
        glVertex2f(-0.306f, -0.213f);
        glVertex2f(-0.300f, -0.217f);
        glVertex2f(-0.294f, -0.213f);
    glEnd();
    glLineWidth(1.0f);

    // Neck with subtle chin shadow
    glColor3ub(218, 162, 118);
    glBegin(GL_QUADS);
        glVertex2f(-0.308f, -0.234f);
        glVertex2f(-0.292f, -0.234f);
        glVertex2f(-0.292f, -0.262f);
        glVertex2f(-0.308f, -0.262f);
    glEnd();

    // Shirt / upper body (or longer flared raincoat for kid)
    if (wearRaincoat) {
        glColor3ub(252, 196, 22);
        glBegin(GL_POLYGON);
            glVertex2f(-0.312f, -0.252f);
            glVertex2f(-0.288f, -0.252f);
            glVertex2f(-0.260f, -0.274f);
            glVertex2f(-0.254f, -0.495f);
            glVertex2f(-0.346f, -0.495f);
            glVertex2f(-0.340f, -0.274f);
        glEnd();
        // Raincoat collar & front storm flap
        glColor3ub(228, 158, 12);
        glBegin(GL_QUADS);
            glVertex2f(-0.304f, -0.256f);
            glVertex2f(-0.296f, -0.256f);
            glVertex2f(-0.296f, -0.495f);
            glVertex2f(-0.304f, -0.495f);
        glEnd();
        glColor3ub(214, 142, 10);
        glLineWidth(1.5f);
        glBegin(GL_LINES);
            glVertex2f(-0.346f, -0.492f); glVertex2f(-0.254f, -0.492f);
        glEnd();
        glLineWidth(1.0f);
    } else {
        glColor3ub(shirtR, shirtG, shirtB);
        glBegin(GL_POLYGON);
            glVertex2f(-0.309f, -0.256f);
            glVertex2f(-0.291f, -0.256f);
            glVertex2f(-0.262f, -0.274f);
            glVertex2f(-0.271f, -0.442f);
            glVertex2f(-0.329f, -0.442f);
            glVertex2f(-0.338f, -0.274f);
        glEnd();
    }

    // Sleeves matching shirt (or full-length raincoat sleeves)
    if (wearRaincoat) {
        glColor3ub(252, 196, 22);
        glBegin(GL_QUADS);
            glVertex2f(-0.340f, -0.274f);
            glVertex2f(-0.330f, -0.304f);
            glVertex2f(-0.344f, -0.432f);
            glVertex2f(-0.358f, -0.428f);

            glVertex2f(-0.260f, -0.274f);
            glVertex2f(-0.242f, -0.428f);
            glVertex2f(-0.256f, -0.432f);
            glVertex2f(-0.270f, -0.304f);
        glEnd();
    } else {
        glColor3ub(shirtR, shirtG, shirtB);
        glBegin(GL_QUADS);
            glVertex2f(-0.338f, -0.274f);
            glVertex2f(-0.329f, -0.304f);
            glVertex2f(-0.337f, -0.352f);
            glVertex2f(-0.353f, -0.344f);

            glVertex2f(-0.262f, -0.274f);
            glVertex2f(-0.247f, -0.344f);
            glVertex2f(-0.263f, -0.352f);
            glVertex2f(-0.271f, -0.304f);
        glEnd();
    }

    // Collar / neckline (when not in raincoat)
    if (!wearRaincoat) {
        glColor3ub(248, 236, 215);
        glBegin(GL_TRIANGLES);
            glVertex2f(-0.310f, -0.256f);
            glVertex2f(-0.290f, -0.256f);
            glVertex2f(-0.300f, -0.280f);
        glEnd();
    }

    // Forearms and hands
    glColor3ub(235, 180, 136);
    if (!wearRaincoat) {
        glBegin(GL_QUADS);
            glVertex2f(-0.351f, -0.346f);
            glVertex2f(-0.339f, -0.350f);
            glVertex2f(-0.345f, -0.436f);
            glVertex2f(-0.357f, -0.434f);
        glEnd();
    }
    circleFill(-0.351f, -0.439f, 0.013f);

    if (holdUmbrella) {
        // Right forearm raised slightly to hold umbrella handle
        glBegin(GL_QUADS);
            glVertex2f(-0.261f, -0.350f);
            glVertex2f(-0.249f, -0.346f);
            glVertex2f(-0.236f, -0.376f);
            glVertex2f(-0.248f, -0.382f);
        glEnd();
        circleFill(-0.242f, -0.378f, 0.013f);
    } else {
        if (!wearRaincoat) {
            glBegin(GL_QUADS);
                glVertex2f(-0.261f, -0.350f);
                glVertex2f(-0.249f, -0.346f);
                glVertex2f(-0.243f, -0.434f);
                glVertex2f(-0.255f, -0.436f);
            glEnd();
        }
        circleFill(-0.249f, -0.439f, 0.013f);
    }

    if (style == 1) {
        // Long colourful sari skirt with draped pallu and gold border
        glColor3ub(145, 28, 190);
        glBegin(GL_POLYGON);
            glVertex2f(-0.329f, -0.438f);
            glVertex2f(-0.271f, -0.438f);
            glVertex2f(-0.248f, -0.655f);
            glVertex2f(-0.352f, -0.655f);
        glEnd();
        // Draped diagonal sari pallu across torso
        glColor3ub(168, 42, 212);
        glBegin(GL_QUADS);
            glVertex2f(-0.329f, -0.438f);
            glVertex2f(-0.304f, -0.438f);
            glVertex2f(-0.262f, -0.274f);
            glVertex2f(-0.278f, -0.270f);
        glEnd();
        // Gold borders on pallu & sari hem
        glColor3ub(248, 198, 42);
        glBegin(GL_QUADS);
            glVertex2f(-0.352f, -0.642f);
            glVertex2f(-0.248f, -0.642f);
            glVertex2f(-0.248f, -0.655f);
            glVertex2f(-0.352f, -0.655f);
        glEnd();
        glLineWidth(2.5f);
        glBegin(GL_LINES);
            glVertex2f(-0.326f, -0.436f);
            glVertex2f(-0.277f, -0.271f);
        glEnd();
        glLineWidth(1.0f);
        // Feet visible below the sari
        glColor3ub(55, 36, 28);
        glBegin(GL_QUADS);
            glVertex2f(-0.334f, -0.655f);
            glVertex2f(-0.312f, -0.655f);
            glVertex2f(-0.309f, -0.672f);
            glVertex2f(-0.337f, -0.672f);

            glVertex2f(-0.288f, -0.655f);
            glVertex2f(-0.266f, -0.655f);
            glVertex2f(-0.263f, -0.672f);
            glVertex2f(-0.291f, -0.672f);
        glEnd();
    } else {
        if (!wearRaincoat) {
            // Belt
            glColor3ub(48, 32, 22);
            glBegin(GL_QUADS);
                glVertex2f(-0.329f, -0.434f);
                glVertex2f(-0.271f, -0.434f);
                glVertex2f(-0.271f, -0.446f);
                glVertex2f(-0.329f, -0.446f);
            glEnd();
        }

        // Two proportional trouser legs
        glColor3ub(40, 62, 118);
        glBegin(GL_QUADS);
            glVertex2f(-0.328f, -0.446f);
            glVertex2f(-0.302f, -0.446f);
            glVertex2f(-0.306f, -0.635f);
            glVertex2f(-0.332f, -0.635f);

            glVertex2f(-0.298f, -0.446f);
            glVertex2f(-0.272f, -0.446f);
            glVertex2f(-0.268f, -0.635f);
            glVertex2f(-0.294f, -0.635f);
        glEnd();

        // Shoes (or yellow rain boots for kid when raining)
        if (wearRaincoat) {
            glColor3ub(235, 170, 18);
            glBegin(GL_QUADS);
                glVertex2f(-0.334f, -0.598f); glVertex2f(-0.304f, -0.598f); glVertex2f(-0.304f, -0.658f); glVertex2f(-0.340f, -0.658f);
                glVertex2f(-0.296f, -0.598f); glVertex2f(-0.266f, -0.598f); glVertex2f(-0.260f, -0.658f); glVertex2f(-0.296f, -0.658f);
            glEnd();
        } else {
            glColor3ub(35, 27, 23);
            glBegin(GL_QUADS);
                glVertex2f(-0.336f, -0.635f);
                glVertex2f(-0.305f, -0.635f);
                glVertex2f(-0.305f, -0.658f);
                glVertex2f(-0.340f, -0.658f);

                glVertex2f(-0.295f, -0.635f);
                glVertex2f(-0.264f, -0.635f);
                glVertex2f(-0.260f, -0.658f);
                glVertex2f(-0.295f, -0.658f);
            glEnd();
        }

        // Shirt / raincoat buttons
        glColor3ub(wearRaincoat ? 205 : 245, wearRaincoat ? 130 : 225, wearRaincoat ? 10 : 180);
        circleFill(-0.300f, -0.308f, 0.0045f);
        circleFill(-0.300f, -0.342f, 0.0045f);
        circleFill(-0.300f, -0.376f, 0.0045f);
    }

    // Umbrella carried by adult visitors during rain
    if (holdUmbrella) {
        GLfloat umbOpen = (rainFactor - 0.10f) / 0.90f;
        if (umbOpen > 1.0f) umbOpen = 1.0f;
        GLfloat umbRx = 0.095f * umbOpen;
        GLfloat umbRy = 0.062f * umbOpen;
        GLfloat topX = -0.285f;
        GLfloat topY = -0.052f;
        GLfloat rimY = -0.102f;

        // Shaft & handle
        glColor3ub(55, 45, 40);
        glLineWidth(2.4f);
        glBegin(GL_LINES);
            glVertex2f(-0.242f, -0.378f);
            glVertex2f(topX, topY + 0.012f);
            glVertex2f(-0.242f, -0.378f);
            glVertex2f(-0.240f, -0.404f);
        glEnd();
        glLineWidth(1.0f);

        // Multi-panel dome canopy
        int segs = 24;
        for (int s = 0; s < segs; s++) {
            GLfloat a0 = (GLfloat)(PI * s / segs);
            GLfloat a1 = (GLfloat)(PI * (s + 1) / segs);
            if ((s / 4) % 2 == 0) {
                if (style == 1) glColor3ub(210, 42, 72);
                else glColor3ub(28, 78, 156);
            } else {
                if (style == 1) glColor3ub(248, 224, 230);
                else glColor3ub(58, 136, 212);
            }
            glBegin(GL_TRIANGLES);
                glVertex2f(topX, topY);
                glVertex2f(topX + umbRx * cos(a0), rimY + umbRy * sin(a0));
                glVertex2f(topX + umbRx * cos(a1), rimY + umbRy * sin(a1));
            glEnd();
        }
        // Finial tip at top of umbrella
        glColor3ub(55, 45, 40);
        circleFill(topX, topY + 0.012f, 0.005f);
    }

    glPopMatrix();
}




// =====================================================
// ADDED STRUCTURE AND PERSON FROM THE NEW COORDINATES
// =====================================================
// =====================================================
// CORRECTED COORDINATE-BASED MARKET STALL
// Stall occupies the area from x = 0.06 to 0.40.
// =====================================================
void drawCoordinateStructureAndPerson()
{
    // Back wall of the stall (darker shaded interior)
    glColor3ub(182, 142, 98);
    glBegin(GL_QUADS);
        glVertex2f(0.12f, -0.25f);
        glVertex2f(0.34f, -0.25f);
        glVertex2f(0.34f, -0.075f);
        glVertex2f(0.12f, -0.075f);
    glEnd();

    // Left pillar: straight, vertical and connected to the roof
    glColor3ub(112, 70, 42);
    glBegin(GL_QUADS);
        glVertex2f(0.085f, -0.34f);
        glVertex2f(0.115f, -0.34f);
        glVertex2f(0.115f, -0.055f);
        glVertex2f(0.085f, -0.055f);
    glEnd();

    // Right pillar
    glBegin(GL_QUADS);
        glVertex2f(0.345f, -0.34f);
        glVertex2f(0.375f, -0.34f);
        glVertex2f(0.375f, -0.055f);
        glVertex2f(0.345f, -0.055f);
    glEnd();

    // Roof: pitched awning with shaded ridge
    glColor3ub(190, 45, 38);
    glBegin(GL_POLYGON);
        glVertex2f(0.055f, -0.055f);
        glVertex2f(0.125f,  0.105f);
        glVertex2f(0.335f,  0.105f);
        glVertex2f(0.405f, -0.055f);
    glEnd();
    glColor3ub(218, 72, 58);
    glBegin(GL_QUADS);
        glVertex2f(0.125f,  0.105f);
        glVertex2f(0.335f,  0.105f);
        glVertex2f(0.360f,  0.045f);
        glVertex2f(0.100f,  0.045f);
    glEnd();

    // Roof fascia / bottom beam
    glColor3ub(112, 65, 38);
    glBegin(GL_QUADS);
        glVertex2f(0.075f, -0.055f);
        glVertex2f(0.385f, -0.055f);
        glVertex2f(0.385f, -0.085f);
        glVertex2f(0.075f, -0.085f);
    glEnd();

    // Colourful triangular flags under the roof beam
    glColor3ub(77, 51, 31);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(0.075f, -0.085f);
        glVertex2f(0.385f, -0.085f);
    glEnd();
    glLineWidth(1.0f);

    glBegin(GL_TRIANGLES);
        // Yellow
        glColor3ub(255, 210, 35);
        glVertex2f(0.075f, -0.085f); glVertex2f(0.125f, -0.085f); glVertex2f(0.100f, -0.135f);
        // Green
        glColor3ub(35, 190, 85);
        glVertex2f(0.127f, -0.085f); glVertex2f(0.177f, -0.085f); glVertex2f(0.152f, -0.135f);
        // Blue
        glColor3ub(45, 115, 220);
        glVertex2f(0.179f, -0.085f); glVertex2f(0.229f, -0.085f); glVertex2f(0.204f, -0.135f);
        // Red
        glColor3ub(235, 55, 65);
        glVertex2f(0.231f, -0.085f); glVertex2f(0.281f, -0.085f); glVertex2f(0.256f, -0.135f);
        // Orange
        glColor3ub(255, 135, 35);
        glVertex2f(0.283f, -0.085f); glVertex2f(0.333f, -0.085f); glVertex2f(0.308f, -0.135f);
        // Pink
        glColor3ub(245, 105, 170);
        glVertex2f(0.335f, -0.085f); glVertex2f(0.385f, -0.085f); glVertex2f(0.360f, -0.135f);
    glEnd();

    // Stall owner: natural round head, rounded hair, eyes, and shirt
    glColor3ub(35, 26, 22);
    circleFill(0.235f, -0.149f, 0.023f);
    glColor3ub(245, 195, 150);
    circleFill(0.235f, -0.156f, 0.021f);
    glColor3ub(35, 26, 22);
    glBegin(GL_POLYGON);
        glVertex2f(0.224f, -0.151f);
        glVertex2f(0.226f, -0.141f);
        glVertex2f(0.235f, -0.136f);
        glVertex2f(0.244f, -0.141f);
        glVertex2f(0.246f, -0.151f);
        glVertex2f(0.239f, -0.147f);
        glVertex2f(0.231f, -0.147f);
    glEnd();
    circleFill(0.231f, -0.156f, 0.0025f);
    circleFill(0.239f, -0.156f, 0.0025f);
    glColor3ub(45, 155, 90);
    glBegin(GL_POLYGON);
        glVertex2f(0.212f, -0.180f);
        glVertex2f(0.258f, -0.180f);
        glVertex2f(0.262f, -0.240f);
        glVertex2f(0.208f, -0.240f);
    glEnd();

    // Counter top (shelf) with highlight edge
    glColor3ub(195, 136, 80);
    glBegin(GL_QUADS);
        glVertex2f(0.065f, -0.225f);
        glVertex2f(0.395f, -0.225f);
        glVertex2f(0.375f, -0.255f);
        glVertex2f(0.085f, -0.255f);
    glEnd();

    // Counter front panel + recessed inset
    glColor3ub(105, 65, 39);
    glBegin(GL_QUADS);
        glVertex2f(0.105f, -0.255f);
        glVertex2f(0.355f, -0.255f);
        glVertex2f(0.355f, -0.34f);
        glVertex2f(0.105f, -0.34f);
    glEnd();
    glColor3ub(122, 78, 48);
    glBegin(GL_QUADS);
        glVertex2f(0.120f, -0.268f);
        glVertex2f(0.340f, -0.268f);
        glVertex2f(0.340f, -0.326f);
        glVertex2f(0.120f, -0.326f);
    glEnd();

    // Bottom base / foot rail
    glColor3ub(91, 54, 34);
    glBegin(GL_QUADS);
        glVertex2f(0.075f, -0.34f);
        glVertex2f(0.385f, -0.34f);
        glVertex2f(0.365f, -0.365f);
        glVertex2f(0.095f, -0.365f);
    glEnd();

    // Three realistic clay pots displayed on the counter (body, neck, rim, highlight)
    glColor3ub(178, 88, 46);
    circleFill(0.17f, -0.205f, 0.024f);
    circleFill(0.24f, -0.205f, 0.024f);
    circleFill(0.31f, -0.205f, 0.024f);
    glColor3ub(135, 62, 32);
    glBegin(GL_QUADS);
        glVertex2f(0.163f, -0.183f); glVertex2f(0.177f, -0.183f); glVertex2f(0.175f, -0.174f); glVertex2f(0.165f, -0.174f);
        glVertex2f(0.233f, -0.183f); glVertex2f(0.247f, -0.183f); glVertex2f(0.245f, -0.174f); glVertex2f(0.235f, -0.174f);
        glVertex2f(0.303f, -0.183f); glVertex2f(0.317f, -0.183f); glVertex2f(0.315f, -0.174f); glVertex2f(0.305f, -0.174f);
    glEnd();
    glColor3ub(212, 124, 78);
    circleFill(0.166f, -0.197f, 0.005f);
    circleFill(0.236f, -0.197f, 0.005f);
    circleFill(0.306f, -0.197f, 0.005f);
    glColor3ub(103, 58, 37);
    circleLine(0.17f, -0.205f, 0.024f);
    circleLine(0.24f, -0.205f, 0.024f);
    circleLine(0.31f, -0.205f, 0.024f);

    // Roll-down shutter closes this stall at night
    if (nightFactor > 0.01f) {
        GLfloat sTop = -0.085f;
        GLfloat sBot = -0.085f - 0.140f * nightFactor;
        glColor3ub(92, 98, 108);
        glBegin(GL_QUADS);
            glVertex2f(0.115f, sTop);
            glVertex2f(0.345f, sTop);
            glVertex2f(0.345f, sBot);
            glVertex2f(0.115f, sBot);
        glEnd();
        glColor3ub(64, 70, 78);
        glLineWidth(1.2f);
        glBegin(GL_LINES);
        for (GLfloat y = sTop - 0.022f; y > sBot + 0.008f; y -= 0.022f) {
            glVertex2f(0.115f, y); glVertex2f(0.345f, y);
        }
        glEnd();
        glColor3ub(54, 58, 66);
        glBegin(GL_QUADS);
            glVertex2f(0.115f, sBot + 0.010f);
            glVertex2f(0.345f, sBot + 0.010f);
            glVertex2f(0.345f, sBot);
            glVertex2f(0.115f, sBot);
        glEnd();
        glLineWidth(1.0f);
        if (nightFactor > 0.65f) {
            glColor3ub(135, 32, 32);
            glBegin(GL_QUADS);
                glVertex2f(0.185f, -0.140f); glVertex2f(0.275f, -0.140f);
                glVertex2f(0.275f, -0.180f); glVertex2f(0.185f, -0.180f);
            glEnd();
            glColor3ub(240, 235, 225);
            glRasterPos2f(0.197f, -0.167f);
            const char cls[] = "CLOSED";
            for (int c = 0; cls[c] != '\0'; c++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, cls[c]);
        }
    }
}


// =====================================================
// ADDITIONAL PINWHEEL STALL
// Added separately so the original code remains unchanged.
// =====================================================
void drawPinwheelStall()
{
    glPushMatrix();
    glTranslatef(0.72f, -0.18f, 0.0f);
    glScalef(0.68f, 0.68f, 1.0f);

    // Back wall
    glColor3ub(48, 48, 62);
    glBegin(GL_QUADS);
        glVertex2f(-0.25f, 0.12f);
        glVertex2f( 0.25f, 0.12f);
        glVertex2f( 0.25f,-0.22f);
        glVertex2f(-0.25f,-0.22f);
    glEnd();

    // Left and right wooden pillars
    glColor3ub(112, 65, 38);
    glBegin(GL_QUADS);
        glVertex2f(-0.28f, 0.12f);
        glVertex2f(-0.25f, 0.12f);
        glVertex2f(-0.25f,-0.25f);
        glVertex2f(-0.28f,-0.25f);

        glVertex2f( 0.25f, 0.12f);
        glVertex2f( 0.28f, 0.12f);
        glVertex2f( 0.28f,-0.25f);
        glVertex2f( 0.25f,-0.25f);
    glEnd();

    // Smaller canopy with straight purple and white rectangular panels
    // The panels are kept vertical instead of using diagonal stripes.
    glBegin(GL_QUADS);
        glColor3ub(145, 25, 190); // Purple panel 1
        glVertex2f(-0.30f, 0.27f);
        glVertex2f(-0.20f, 0.27f);
        glVertex2f(-0.20f, 0.13f);
        glVertex2f(-0.30f, 0.13f);

        glColor3ub(255, 255, 245); // White panel 1
        glVertex2f(-0.20f, 0.27f);
        glVertex2f(-0.10f, 0.27f);
        glVertex2f(-0.10f, 0.13f);
        glVertex2f(-0.20f, 0.13f);

        glColor3ub(145, 25, 190); // Purple panel 2
        glVertex2f(-0.10f, 0.27f);
        glVertex2f( 0.00f, 0.27f);
        glVertex2f( 0.00f, 0.13f);
        glVertex2f(-0.10f, 0.13f);

        glColor3ub(255, 255, 245); // White panel 2
        glVertex2f( 0.00f, 0.27f);
        glVertex2f( 0.10f, 0.27f);
        glVertex2f( 0.10f, 0.13f);
        glVertex2f( 0.00f, 0.13f);

        glColor3ub(145, 25, 190); // Purple panel 3
        glVertex2f( 0.10f, 0.27f);
        glVertex2f( 0.20f, 0.27f);
        glVertex2f( 0.20f, 0.13f);
        glVertex2f( 0.10f, 0.13f);

        glColor3ub(255, 255, 245); // White panel 3
        glVertex2f( 0.20f, 0.27f);
        glVertex2f( 0.30f, 0.27f);
        glVertex2f( 0.30f, 0.13f);
        glVertex2f( 0.20f, 0.13f);
    glEnd();

    // Narrow canopy front edge
    glColor3ub(70, 35, 95);
    glBegin(GL_QUADS);
        glVertex2f(-0.30f, 0.13f);
        glVertex2f( 0.30f, 0.13f);
        glVertex2f( 0.30f, 0.095f);
        glVertex2f(-0.30f, 0.095f);
    glEnd();

    // Seven colourful triangular flags for stall 2
    glBegin(GL_TRIANGLES);
        // Flag 1 - Yellow
        glColor3ub(255, 210, 35);
        glVertex2f(-0.27f, 0.095f); glVertex2f(-0.21f, 0.095f); glVertex2f(-0.24f, 0.045f);
        // Flag 2 - Green
        glColor3ub(35, 190, 85);
        glVertex2f(-0.19f, 0.095f); glVertex2f(-0.13f, 0.095f); glVertex2f(-0.16f, 0.045f);
        // Flag 3 - Blue
        glColor3ub(45, 115, 220);
        glVertex2f(-0.11f, 0.095f); glVertex2f(-0.05f, 0.095f); glVertex2f(-0.08f, 0.045f);
        // Flag 4 - Red
        glColor3ub(235, 55, 65);
        glVertex2f(-0.03f, 0.095f); glVertex2f(0.03f, 0.095f); glVertex2f(0.00f, 0.045f);
        // Flag 5 - Orange
        glColor3ub(255, 135, 35);
        glVertex2f(0.05f, 0.095f); glVertex2f(0.11f, 0.095f); glVertex2f(0.08f, 0.045f);
        // Flag 6 - Pink
        glColor3ub(245, 105, 170);
        glVertex2f(0.13f, 0.095f); glVertex2f(0.19f, 0.095f); glVertex2f(0.16f, 0.045f);
        // Flag 7 - Cyan
        glColor3ub(35, 205, 210);
        glVertex2f(0.21f, 0.095f); glVertex2f(0.27f, 0.095f); glVertex2f(0.24f, 0.045f);
    glEnd();

    // Stall owner: round head, rounded hair, eyes, and blue shirt behind the counter
    glColor3ub(35, 26, 22);
    circleFill(-0.10f, 0.012f, 0.029f);
    glColor3ub(245, 195, 150);
    circleFill(-0.10f, 0.004f, 0.027f);
    glColor3ub(35, 26, 22);
    glBegin(GL_POLYGON);
        glVertex2f(-0.114f, 0.010f);
        glVertex2f(-0.111f, 0.024f);
        glVertex2f(-0.100f, 0.030f);
        glVertex2f(-0.089f, 0.024f);
        glVertex2f(-0.086f, 0.010f);
        glVertex2f(-0.095f, 0.015f);
        glVertex2f(-0.105f, 0.015f);
    glEnd();
    circleFill(-0.105f, 0.004f, 0.003f);
    circleFill(-0.095f, 0.004f, 0.003f);
    glColor3ub(35, 95, 235);
    glBegin(GL_POLYGON);
        glVertex2f(-0.130f, -0.028f);
        glVertex2f(-0.070f, -0.028f);
        glVertex2f(-0.064f, -0.095f);
        glVertex2f(-0.136f, -0.095f);
    glEnd();

    // Counter shelf is drawn over the lower part of the owner,
    // so the person appears to be standing inside the stall.
    glColor3ub(190, 115, 58);
    glBegin(GL_QUADS);
        glVertex2f(-0.25f,-0.075f);
        glVertex2f( 0.25f,-0.075f);
        glVertex2f( 0.28f,-0.11f);
        glVertex2f(-0.28f,-0.11f);
    glEnd();

    // Brown counter front
    glColor3ub(145, 75, 28);
    glBegin(GL_QUADS);
        glVertex2f(-0.25f,-0.11f);
        glVertex2f( 0.25f,-0.11f);
        glVertex2f( 0.25f,-0.25f);
        glVertex2f(-0.25f,-0.25f);
    glEnd();

    // Wooden counter outline
    glColor3ub(70, 42, 27);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-0.25f,-0.11f);
        glVertex2f( 0.25f,-0.11f);
        glVertex2f( 0.25f,-0.25f);
        glVertex2f(-0.25f,-0.25f);
    glEnd();
    glLineWidth(1.0f);

    // Three pinwheel sticks
    glColor3ub(225, 190, 70);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.16f,-0.075f);
        glVertex2f(-0.16f, 0.015f);
        glVertex2f( 0.00f,-0.075f);
        glVertex2f( 0.00f, 0.015f);
        glVertex2f( 0.16f,-0.075f);
        glVertex2f( 0.16f, 0.015f);
    glEnd();
    glLineWidth(1.0f);

    // Pinwheel 1 - crisp 4-blade pinwheel (aspect-corrected)
    glBegin(GL_TRIANGLES);
        glColor3ub(255, 210, 25);
        glVertex2f(-0.16f, 0.015f); glVertex2f(-0.19f, 0.045f); glVertex2f(-0.16f, 0.065f);
        glVertex2f(-0.16f, 0.015f); glVertex2f(-0.13f, -0.015f); glVertex2f(-0.16f, -0.035f);
        glColor3ub(225, 45, 45);
        glVertex2f(-0.16f, 0.015f); glVertex2f(-0.13f, 0.045f); glVertex2f(-0.12f, 0.015f);
        glVertex2f(-0.16f, 0.015f); glVertex2f(-0.19f, -0.015f); glVertex2f(-0.20f, 0.015f);

        // Pinwheel 2 - blue and red blades
        glColor3ub(45, 150, 225);
        glVertex2f(0.00f, 0.015f); glVertex2f(-0.03f, 0.045f); glVertex2f(0.00f, 0.065f);
        glVertex2f(0.00f, 0.015f); glVertex2f(0.03f, -0.015f); glVertex2f(0.00f, -0.035f);
        glColor3ub(220, 55, 55);
        glVertex2f(0.00f, 0.015f); glVertex2f(0.03f, 0.045f); glVertex2f(0.04f, 0.015f);
        glVertex2f(0.00f, 0.015f); glVertex2f(-0.03f, -0.015f); glVertex2f(-0.04f, 0.015f);

        // Pinwheel 3 - yellow and red blades
        glColor3ub(255, 210, 25);
        glVertex2f(0.16f, 0.015f); glVertex2f(0.13f, 0.045f); glVertex2f(0.16f, 0.065f);
        glVertex2f(0.16f, 0.015f); glVertex2f(0.19f, -0.015f); glVertex2f(0.16f, -0.035f);
        glColor3ub(225, 45, 45);
        glVertex2f(0.16f, 0.015f); glVertex2f(0.19f, 0.045f); glVertex2f(0.20f, 0.015f);
        glVertex2f(0.16f, 0.015f); glVertex2f(0.13f, -0.015f); glVertex2f(0.12f, 0.015f);
    glEnd();

    // Pinwheel centers
    glColor3ub(255, 230, 100);
    circleFill(-0.16f, 0.015f, 0.010f);
    circleFill( 0.00f, 0.015f, 0.010f);
    circleFill( 0.16f, 0.015f, 0.010f);

    // Roll-down shutter closes pinwheel stall at night
    if (nightFactor > 0.01f) {
        GLfloat sTop = 0.095f;
        GLfloat sBot = 0.095f - 0.170f * nightFactor;
        glColor3ub(92, 98, 108);
        glBegin(GL_QUADS);
            glVertex2f(-0.25f, sTop);
            glVertex2f( 0.25f, sTop);
            glVertex2f( 0.25f, sBot);
            glVertex2f(-0.25f, sBot);
        glEnd();
        glColor3ub(64, 70, 78);
        glLineWidth(1.2f);
        glBegin(GL_LINES);
        for (GLfloat y = sTop - 0.026f; y > sBot + 0.008f; y -= 0.026f) {
            glVertex2f(-0.25f, y); glVertex2f(0.25f, y);
        }
        glEnd();
        glColor3ub(54, 58, 66);
        glBegin(GL_QUADS);
            glVertex2f(-0.25f, sBot + 0.012f);
            glVertex2f( 0.25f, sBot + 0.012f);
            glVertex2f( 0.25f, sBot);
            glVertex2f(-0.25f, sBot);
        glEnd();
        glLineWidth(1.0f);
        if (nightFactor > 0.65f) {
            glColor3ub(135, 32, 32);
            glBegin(GL_QUADS);
                glVertex2f(-0.095f, 0.030f); glVertex2f(0.095f, 0.030f);
                glVertex2f( 0.095f,-0.025f); glVertex2f(-0.095f,-0.025f);
            glEnd();
            glColor3ub(240, 235, 225);
            glRasterPos2f(-0.068f, -0.007f);
            const char cls[] = "CLOSED";
            for (int c = 0; cls[c] != '\0'; c++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, cls[c]);
        }
    }

    glPopMatrix();
}



// House-1 and House-2
// C++ OpenGL / GLUT

void house1()
{
    // House-1 Body
    glColor3f(0.98f, 0.85f, 0.62f);
    glBegin(GL_QUADS);
        glVertex2f(-0.18f, -0.12f);
        glVertex2f(-0.18f,  0.00f);
        glVertex2f(-0.34f,  0.00f);
        glVertex2f(-0.34f, -0.12f);
    glEnd();

    // Subtle eave shadow
    glColor3f(0.86f, 0.72f, 0.50f);
    glBegin(GL_QUADS);
        glVertex2f(-0.18f, -0.015f);
        glVertex2f(-0.18f,  0.00f);
        glVertex2f(-0.34f,  0.00f);
        glVertex2f(-0.34f, -0.015f);
    glEnd();

    // House-1 Door + frame
    glColor3f(0.45f, 0.27f, 0.14f);
    glBegin(GL_QUADS);
        glVertex2f(-0.218f, -0.12f);
        glVertex2f(-0.218f, -0.056f);
        glVertex2f(-0.262f, -0.056f);
        glVertex2f(-0.262f, -0.12f);
    glEnd();
    glColor3f(0.58f, 0.36f, 0.19f);
    glBegin(GL_QUADS);
        glVertex2f(-0.222f, -0.12f);
        glVertex2f(-0.222f, -0.060f);
        glVertex2f(-0.258f, -0.060f);
        glVertex2f(-0.258f, -0.12f);
    glEnd();

    // House-1 Window with panes
    glColor3f(0.45f, 0.27f, 0.14f);
    glBegin(GL_QUADS);
        glVertex2f(-0.278f, -0.082f);
        glVertex2f(-0.278f, -0.038f);
        glVertex2f(-0.322f, -0.038f);
        glVertex2f(-0.322f, -0.082f);
    glEnd();
    glColor3f(0.75f, 0.90f, 0.98f);
    glBegin(GL_QUADS);
        glVertex2f(-0.282f, -0.078f);
        glVertex2f(-0.282f, -0.042f);
        glVertex2f(-0.318f, -0.042f);
        glVertex2f(-0.318f, -0.078f);
    glEnd();
    glColor3f(0.45f, 0.27f, 0.14f);
    glBegin(GL_LINES);
        glVertex2f(-0.300f, -0.078f); glVertex2f(-0.300f, -0.042f);
        glVertex2f(-0.318f, -0.060f); glVertex2f(-0.282f, -0.060f);
    glEnd();

    // House-1 Roof with highlight ridge
    glColor3f(0.58f, 0.38f, 0.22f);
    glBegin(GL_QUADS);
        glVertex2f(-0.16f, 0.00f);
        glVertex2f(-0.22f, 0.08f);
        glVertex2f(-0.32f, 0.08f);
        glVertex2f(-0.36f, 0.00f);
    glEnd();
    glColor3f(0.68f, 0.46f, 0.28f);
    glBegin(GL_QUADS);
        glVertex2f(-0.19f, 0.04f);
        glVertex2f(-0.22f, 0.08f);
        glVertex2f(-0.32f, 0.08f);
        glVertex2f(-0.34f, 0.04f);
    glEnd();
}

void house2()
{
    // House-2 Body
    glColor3f(0.98f, 0.85f, 0.62f);
    glBegin(GL_QUADS);
        glVertex2f( 0.08f, -0.10f);
        glVertex2f( 0.08f,  0.00f);
        glVertex2f(-0.04f,  0.00f);
        glVertex2f(-0.04f, -0.10f);
    glEnd();

    // Subtle eave shadow
    glColor3f(0.86f, 0.72f, 0.50f);
    glBegin(GL_QUADS);
        glVertex2f( 0.08f, -0.012f);
        glVertex2f( 0.08f,  0.00f);
        glVertex2f(-0.04f,  0.00f);
        glVertex2f(-0.04f, -0.012f);
    glEnd();

    // House-2 Door
    glColor3f(0.45f, 0.27f, 0.14f);
    glBegin(GL_QUADS);
        glVertex2f(0.042f, -0.10f);
        glVertex2f(0.042f, -0.038f);
        glVertex2f(-0.002f, -0.038f);
        glVertex2f(-0.002f, -0.10f);
    glEnd();
    glColor3f(0.58f, 0.36f, 0.19f);
    glBegin(GL_QUADS);
        glVertex2f(0.038f, -0.10f);
        glVertex2f(0.038f, -0.042f);
        glVertex2f(0.002f, -0.042f);
        glVertex2f(0.002f, -0.10f);
    glEnd();

    // House-2 Windows with panes
    glColor3f(0.45f, 0.27f, 0.14f);
    glBegin(GL_QUADS);
        glVertex2f(-0.010f, -0.044f);
        glVertex2f(-0.010f, -0.012f);
        glVertex2f(-0.034f, -0.012f);
        glVertex2f(-0.034f, -0.044f);

        glVertex2f(0.074f, -0.044f);
        glVertex2f(0.074f, -0.012f);
        glVertex2f(0.050f, -0.012f);
        glVertex2f(0.050f, -0.044f);
    glEnd();
    glColor3f(0.75f, 0.90f, 0.98f);
    glBegin(GL_QUADS);
        glVertex2f(-0.013f, -0.041f);
        glVertex2f(-0.013f, -0.015f);
        glVertex2f(-0.031f, -0.015f);
        glVertex2f(-0.031f, -0.041f);

        glVertex2f(0.071f, -0.041f);
        glVertex2f(0.071f, -0.015f);
        glVertex2f(0.053f, -0.015f);
        glVertex2f(0.053f, -0.041f);
    glEnd();

    // House-2 Roof with highlight ridge
    glColor3f(0.58f, 0.38f, 0.22f);
    glBegin(GL_QUADS);
        glVertex2f( 0.10f, 0.00f);
        glVertex2f( 0.06f, 0.06f);
        glVertex2f(-0.04f, 0.06f);
        glVertex2f(-0.06f, 0.00f);
    glEnd();
    glColor3f(0.68f, 0.46f, 0.28f);
    glBegin(GL_QUADS);
        glVertex2f( 0.08f, 0.03f);
        glVertex2f( 0.06f, 0.06f);
        glVertex2f(-0.04f, 0.06f);
        glVertex2f(-0.05f, 0.03f);
    glEnd();
}

void display() {

   glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

   glClear(GL_COLOR_BUFFER_BIT);

   glLoadIdentity();



   GLfloat skyDay = 1.0f - nightFactor;
   GLfloat skyMist = 0.35f * rainFactor * skyDay;

   glBegin(GL_QUADS);
        // Bottom Left
        glColor3f(
            (0.72f * skyDay + 0.09f * nightFactor) * (1.0f - skyMist) + 0.42f * skyMist,
            (0.89f * skyDay + 0.14f * nightFactor) * (1.0f - skyMist) + 0.48f * skyMist,
            (1.00f * skyDay + 0.30f * nightFactor) * (1.0f - skyMist) + 0.56f * skyMist
        );
        glVertex2f(-1.0f, -0.1f);

        // Bottom Right
        glColor3f(
            (0.82f * skyDay + 0.11f * nightFactor) * (1.0f - skyMist) + 0.45f * skyMist,
            (0.94f * skyDay + 0.17f * nightFactor) * (1.0f - skyMist) + 0.51f * skyMist,
            (1.00f * skyDay + 0.34f * nightFactor) * (1.0f - skyMist) + 0.58f * skyMist
        );
        glVertex2f(1.0f, -0.1f);

        // Top Right
        glColor3f(
            (0.35f * skyDay + 0.02f * nightFactor) * (1.0f - skyMist) + 0.30f * skyMist,
            (0.70f * skyDay + 0.04f * nightFactor) * (1.0f - skyMist) + 0.36f * skyMist,
            (0.95f * skyDay + 0.14f * nightFactor) * (1.0f - skyMist) + 0.44f * skyMist
        );
        glVertex2f(1.0f, 1.0f);

        // Top Left
        glColor3f(
            (0.25f * skyDay + 0.01f * nightFactor) * (1.0f - skyMist) + 0.28f * skyMist,
            (0.60f * skyDay + 0.03f * nightFactor) * (1.0f - skyMist) + 0.34f * skyMist,
            (0.90f * skyDay + 0.11f * nightFactor) * (1.0f - skyMist) + 0.42f * skyMist
        );
        glVertex2f(-1.0f, 1.0f);
    glEnd();



    // Grass strip with sunlit horizon gradient
    glBegin(GL_QUADS);
        glColor3f(0.45f, 0.74f, 0.24f);
        glVertex2f(-1.0f, -0.22f);
        glVertex2f( 1.0f, -0.22f);
        glColor3f(0.58f, 0.85f, 0.33f);
        glVertex2f( 1.0f, -0.10f);
        glVertex2f(-1.0f, -0.10f);
    glEnd();

    // Fairground earth with subtle foreground depth gradient
    glBegin(GL_QUADS);
        glColor3f(0.94f, 0.73f, 0.47f);
        glVertex2f(-1.0f, -1.0f);
        glVertex2f( 1.0f, -1.0f);
        glColor3f(1.00f, 0.82f, 0.58f);
        glVertex2f( 1.0f, -0.22f);
        glVertex2f(-1.0f, -0.22f);
    glEnd();

    // Subtle dirt pathway leading toward the Entry Gate
    glBegin(GL_QUADS);
        glColor4ub(218, 168, 108, 120);
        glVertex2f(-0.46f, -1.00f);
        glVertex2f( 0.24f, -1.00f);
        glColor4ub(228, 182, 124, 90);
        glVertex2f( 0.14f, -0.22f);
        glVertex2f(-0.36f, -0.22f);
    glEnd();

    // Soft glowing sun (fades and sets smoothly during Day -> Night transition)
    GLfloat sunVis = (1.0f - nightFactor) * (1.0f - 0.55f * rainFactor);
    if (sunVis > 0.01f) {
        GLfloat sunY = 0.80f - 0.32f * nightFactor;
        glColor4ub(255, 224, 92, (GLubyte)(55.0f * sunVis));
        circleFill(0.84f, sunY, 0.145f);
        glColor4ub(255, 218, 62, (GLubyte)(110.0f * sunVis));
        circleFill(0.84f, sunY, 0.118f);
        glColor4ub(255, 215, 42, (GLubyte)(255.0f * sunVis));
        circleFill(0.84f, sunY, 0.095f);
        glColor4ub(255, 238, 125, (GLubyte)(255.0f * sunVis));
        circleFill(0.84f, sunY, 0.068f);
    }

    // Cloud colors smoothly adapt for day, rain, and night
    GLubyte cShadR = (GLubyte)((226.0f * skyDay + 48.0f * nightFactor) * (1.0f - 0.25f * rainFactor) + 150.0f * 0.25f * rainFactor);
    GLubyte cShadG = (GLubyte)((238.0f * skyDay + 60.0f * nightFactor) * (1.0f - 0.25f * rainFactor) + 160.0f * 0.25f * rainFactor);
    GLubyte cShadB = (GLubyte)((250.0f * skyDay + 92.0f * nightFactor) * (1.0f - 0.25f * rainFactor) + 172.0f * 0.25f * rainFactor);
    GLubyte cTopR  = (GLubyte)((255.0f * skyDay + 72.0f * nightFactor) * (1.0f - 0.25f * rainFactor) + 185.0f * 0.25f * rainFactor);
    GLubyte cTopG  = (GLubyte)((255.0f * skyDay + 86.0f * nightFactor) * (1.0f - 0.25f * rainFactor) + 195.0f * 0.25f * rainFactor);
    GLubyte cTopB  = (GLubyte)((255.0f * skyDay + 122.0f * nightFactor) * (1.0f - 0.25f * rainFactor) + 206.0f * 0.25f * rainFactor);

    // ==============================
    // Cloud 1 - Upper Left (round fluffy puffs + soft underside)
    // ==============================
    glColor3ub(cShadR, cShadG, cShadB);
    circleFill(-0.84f, 0.72f, 0.072f);
    circleFill(-0.77f, 0.71f, 0.085f);
    circleFill(-0.70f, 0.72f, 0.074f);
    circleFill(-0.64f, 0.72f, 0.056f);

    glColor3ub(cTopR, cTopG, cTopB);
    circleFill(-0.84f, 0.74f, 0.072f);
    circleFill(-0.77f, 0.78f, 0.102f);
    circleFill(-0.70f, 0.75f, 0.082f);
    circleFill(-0.64f, 0.735f, 0.058f);

    // ==============================
    // Cloud 2 - Upper Middle
    // ==============================
    glColor3ub(cShadR, cShadG, cShadB);
    circleFill(-0.24f, 0.74f, 0.072f);
    circleFill(-0.16f, 0.73f, 0.090f);
    circleFill(-0.08f, 0.74f, 0.072f);

    glColor3ub(cTopR, cTopG, cTopB);
    circleFill(-0.24f, 0.76f, 0.074f);
    circleFill(-0.16f, 0.79f, 0.108f);
    circleFill(-0.08f, 0.76f, 0.078f);

    // ==============================
    // Cloud 3 - Middle Sky
    // ==============================
    glColor3ub(cShadR, cShadG, cShadB);
    circleFill(0.03f, 0.54f, 0.062f);
    circleFill(0.10f, 0.53f, 0.078f);
    circleFill(0.17f, 0.54f, 0.062f);

    glColor3ub(cTopR, cTopG, cTopB);
    circleFill(0.03f, 0.56f, 0.064f);
    circleFill(0.10f, 0.58f, 0.092f);
    circleFill(0.17f, 0.56f, 0.066f);

    // ==============================
    // Mountains with Lit Left & Shaded Right Slopes
    // ==============================
    // Mountain 1
    glBegin(GL_TRIANGLES);
        glColor3ub(78, 124, 62);
        glVertex2f(-1.00f, -0.10f); glVertex2f(-0.84f,  0.20f); glVertex2f(-0.80f, -0.10f);
        glColor3ub(54, 92, 48);
        glVertex2f(-0.80f, -0.10f); glVertex2f(-0.84f,  0.20f); glVertex2f(-0.56f, -0.10f);
    glEnd();

    // Mountain 2
    glBegin(GL_TRIANGLES);
        glColor3ub(94, 140, 74);
        glVertex2f(-0.84f, -0.10f); glVertex2f(-0.60f,  0.20f); glVertex2f(-0.58f, -0.10f);
        glColor3ub(66, 108, 56);
        glVertex2f(-0.58f, -0.10f); glVertex2f(-0.60f,  0.20f); glVertex2f(-0.34f, -0.10f);
    glEnd();

    // Mountain 3
    glBegin(GL_TRIANGLES);
        glColor3ub(78, 124, 62);
        glVertex2f(-0.54f, -0.10f); glVertex2f(-0.34f,  0.12f); glVertex2f(-0.33f, -0.10f);
        glColor3ub(54, 92, 48);
        glVertex2f(-0.33f, -0.10f); glVertex2f(-0.34f,  0.12f); glVertex2f(-0.18f, -0.10f);
    glEnd();

    // Mountain 4
    glBegin(GL_TRIANGLES);
        glColor3ub(94, 140, 74);
        glVertex2f(-0.34f, -0.10f); glVertex2f(-0.06f,  0.20f); glVertex2f(-0.05f, -0.10f);
        glColor3ub(66, 108, 56);
        glVertex2f(-0.05f, -0.10f); glVertex2f(-0.06f,  0.20f); glVertex2f( 0.16f, -0.10f);
    glEnd();

    // Mountain 5
    glBegin(GL_TRIANGLES);
        glColor3ub(78, 124, 62);
        glVertex2f(-0.02f, -0.10f); glVertex2f( 0.20f,  0.06f); glVertex2f( 0.19f, -0.10f);
        glColor3ub(54, 92, 48);
        glVertex2f( 0.19f, -0.10f); glVertex2f( 0.20f,  0.06f); glVertex2f( 0.34f, -0.10f);
    glEnd();

    // Mountain 6
    glBegin(GL_TRIANGLES);
        glColor3ub(94, 140, 74);
        glVertex2f(0.18f, -0.10f); glVertex2f(0.36f,  0.04f); glVertex2f(0.36f, -0.10f);
        glColor3ub(66, 108, 56);
        glVertex2f(0.36f, -0.10f); glVertex2f(0.36f,  0.04f); glVertex2f(0.54f, -0.10f);
    glEnd();

    // Mountain 7
    glBegin(GL_TRIANGLES);
        glColor3ub(78, 124, 62);
        glVertex2f(0.36f, -0.10f); glVertex2f(0.64f,  0.06f); glVertex2f(0.62f, -0.10f);
        glColor3ub(54, 92, 48);
        glVertex2f(0.62f, -0.10f); glVertex2f(0.64f,  0.06f); glVertex2f(0.80f, -0.10f);
    glEnd();

    // Mountain 8
    glBegin(GL_TRIANGLES);
        glColor3ub(94, 140, 74);
        glVertex2f(0.68f, -0.10f); glVertex2f(0.94f,  0.06f); glVertex2f(0.92f, -0.10f);
        glColor3ub(66, 108, 56);
        glVertex2f(0.92f, -0.10f); glVertex2f(0.94f,  0.06f); glVertex2f(1.10f, -0.10f);
    glEnd();

    // Draw the two small houses in the village background.
    house1();
    house2();

    // ==============================
    // Ferris Wheel (True Circular Rim, 8 Spokes, 8 Hanging Cabins)
    // ==============================
    // A-Frame Supporting Pillars
    glColor3ub(115, 76, 46);
    glBegin(GL_QUADS);
        // Left Leg
        glVertex2f(0.39f, -0.10f);
        glVertex2f(0.42f, -0.10f);
        glVertex2f(0.55f,  0.44f);
        glVertex2f(0.53f,  0.44f);
        // Right Leg
        glVertex2f(0.66f, -0.10f);
        glVertex2f(0.69f, -0.10f);
        glVertex2f(0.55f,  0.44f);
        glVertex2f(0.53f,  0.44f);
        // Cross Brace
        glVertex2f(0.435f, 0.06f);
        glVertex2f(0.645f, 0.06f);
        glVertex2f(0.640f, 0.085f);
        glVertex2f(0.440f, 0.085f);
    glEnd();

    // Wheel Outer Rim & Inner Bracing Ring
    glColor3ub(132, 86, 44);
    glLineWidth(4.0f);
    circleLine(0.54f, 0.44f, 0.28f);
    glColor3ub(175, 126, 72);
    glLineWidth(2.0f);
    circleLine(0.54f, 0.44f, 0.18f);

    // 8 Radial Spokes (rotating with wheelAngle)
    glColor3ub(150, 102, 56);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
    for (int k = 0; k < 8; k++) {
        GLfloat a = wheelAngle + (GLfloat)(k * PI / 4.0);
        GLfloat rx = 0.54f + 0.14f * cos(a);
        GLfloat ry = 0.44f + 0.28f * sin(a);
        glVertex2f(0.54f, 0.44f);
        glVertex2f(rx, ry);
    }
    glEnd();
    glLineWidth(1.0f);

    // Central Hub & Axle
    glColor3ub(214, 161, 71);
    circleFill(0.54f, 0.44f, 0.055f);
    glColor3ub(107, 69, 36);
    circleLine(0.54f, 0.44f, 0.055f);
    circleFill(0.54f, 0.44f, 0.015f);

    // 8 Hanging Gondola Cabins (staying upright as wheel rotates)
    for (int k = 0; k < 8; k++) {
        GLfloat a = wheelAngle + (GLfloat)(k * PI / 4.0);
        GLfloat cx = 0.54f + 0.14f * cos(a);
        GLfloat cy = 0.44f + 0.28f * sin(a);

        // Pivot pin on rim
        glColor3ub(95, 62, 34);
        circleFill(cx, cy, 0.008f);

        // Hanger rod
        glColor3ub(95, 62, 34);
        glLineWidth(1.8f);
        glBegin(GL_LINES);
            glVertex2f(cx, cy);
            glVertex2f(cx, cy - 0.014f);
            glVertex2f(cx - 0.015f, cy - 0.032f);
            glVertex2f(cx - 0.015f, cy - 0.052f);
            glVertex2f(cx + 0.015f, cy - 0.032f);
            glVertex2f(cx + 0.015f, cy - 0.052f);
        glEnd();
        glLineWidth(1.0f);

        // Alternating Roof Color
        if (k % 2 == 0) {
            glColor3ub(56, 128, 178);
        } else {
            glColor3ub(214, 78, 68);
        }
        glBegin(GL_TRIANGLES);
            glVertex2f(cx, cy - 0.012f);
            glVertex2f(cx + 0.025f, cy - 0.034f);
            glVertex2f(cx - 0.025f, cy - 0.034f);
        glEnd();

        // Gondola Basket
        glColor3ub(236, 184, 76);
        glBegin(GL_POLYGON);
            glVertex2f(cx - 0.020f, cy - 0.052f);
            glVertex2f(cx + 0.020f, cy - 0.052f);
            glVertex2f(cx + 0.016f, cy - 0.076f);
            glVertex2f(cx - 0.016f, cy - 0.076f);
        glEnd();
        glColor3ub(145, 92, 42);
        glBegin(GL_QUADS);
            glVertex2f(cx - 0.021f, cy - 0.049f);
            glVertex2f(cx + 0.021f, cy - 0.049f);
            glVertex2f(cx + 0.021f, cy - 0.055f);
            glVertex2f(cx - 0.021f, cy - 0.055f);
        glEnd();
    }



    // ==============================

// ==========================================
    // VILLAGE MARKET STALL
    // ==========================================

    // Back wall (shaded interior)
    glColor3ub(182, 138, 88);
    glBegin(GL_QUADS);
        glVertex2f(-0.86f, -0.23f);
        glVertex2f(-0.50f, -0.23f);
        glVertex2f(-0.50f, -0.055f);
        glVertex2f(-0.86f, -0.055f);
    glEnd();

    // Two supporting pillars
    glColor3ub(112, 70, 42);
    glBegin(GL_QUADS);
        // Left pillar
        glVertex2f(-0.90f, -0.34f);
        glVertex2f(-0.86f, -0.34f);
        glVertex2f(-0.86f, -0.025f);
        glVertex2f(-0.90f, -0.025f);

        // Right pillar
        glVertex2f(-0.50f, -0.34f);
        glVertex2f(-0.46f, -0.34f);
        glVertex2f(-0.46f, -0.025f);
        glVertex2f(-0.50f, -0.025f);
    glEnd();

    // ==========================================
    // PITCHED RED ROOF WITH RIDGE HIGHLIGHT
    // ==========================================
    glColor3ub(190, 35, 30);
    glBegin(GL_POLYGON);
        glVertex2f(-0.96f, -0.025f);
        glVertex2f(-0.68f,  0.125f);
        glVertex2f(-0.40f, -0.025f);
        glVertex2f(-0.44f, -0.065f);
        glVertex2f(-0.92f, -0.065f);
    glEnd();
    glColor3ub(220, 62, 52);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.96f, -0.025f);
        glVertex2f(-0.68f,  0.125f);
        glVertex2f(-0.68f, -0.025f);
    glEnd();

    // ==========================================
    // ROOF SUPPORT BEAM
    // ==========================================
    glColor3ub(112, 65, 38);
    glBegin(GL_QUADS);
        glVertex2f(-0.94f, -0.055f);
        glVertex2f(-0.42f, -0.055f);
        glVertex2f(-0.42f, -0.075f);
        glVertex2f(-0.94f, -0.075f);
    glEnd();

    // ==========================================
    // SIX COLOURFUL TRIANGULAR FLAGS ON SMALL STALL
    // ==========================================
    glBegin(GL_TRIANGLES);
        glColor3ub(255, 210, 35);
        glVertex2f(-0.88f, -0.075f); glVertex2f(-0.82f, -0.075f); glVertex2f(-0.85f, -0.125f);
        glColor3ub(35, 190, 85);
        glVertex2f(-0.81f, -0.075f); glVertex2f(-0.75f, -0.075f); glVertex2f(-0.78f, -0.125f);
        glColor3ub(45, 115, 220);
        glVertex2f(-0.74f, -0.075f); glVertex2f(-0.68f, -0.075f); glVertex2f(-0.71f, -0.125f);
        glColor3ub(235, 55, 65);
        glVertex2f(-0.67f, -0.075f); glVertex2f(-0.61f, -0.075f); glVertex2f(-0.64f, -0.125f);
        glColor3ub(255, 135, 35);
        glVertex2f(-0.60f, -0.075f); glVertex2f(-0.54f, -0.075f); glVertex2f(-0.57f, -0.125f);
        glColor3ub(245, 105, 170);
        glVertex2f(-0.53f, -0.075f); glVertex2f(-0.47f, -0.075f); glVertex2f(-0.50f, -0.125f);
    glEnd();

    // Stall owner: round head, rounded hair, eyes, and shirt
    glColor3ub(35, 26, 22);
    circleFill(-0.68f, -0.149f, 0.023f);
    glColor3ub(245, 195, 150);
    circleFill(-0.68f, -0.156f, 0.021f);
    glColor3ub(35, 26, 22);
    glBegin(GL_POLYGON);
        glVertex2f(-0.691f, -0.151f);
        glVertex2f(-0.689f, -0.141f);
        glVertex2f(-0.680f, -0.136f);
        glVertex2f(-0.671f, -0.141f);
        glVertex2f(-0.669f, -0.151f);
        glVertex2f(-0.676f, -0.147f);
        glVertex2f(-0.684f, -0.147f);
    glEnd();
    circleFill(-0.684f, -0.156f, 0.0025f);
    circleFill(-0.676f, -0.156f, 0.0025f);
    glColor3ub(205, 65, 145);
    glBegin(GL_POLYGON);
        glVertex2f(-0.704f, -0.180f);
        glVertex2f(-0.656f, -0.180f);
        glVertex2f(-0.652f, -0.240f);
        glVertex2f(-0.708f, -0.240f);
    glEnd();

    // ==========================================
    // STALL COUNTER
    // ==========================================
    glColor3ub(105, 65, 39);
    glBegin(GL_QUADS);
        glVertex2f(-0.86f, -0.34f);
        glVertex2f(-0.50f, -0.34f);
        glVertex2f(-0.50f, -0.255f);
        glVertex2f(-0.86f, -0.255f);
    glEnd();
    glColor3ub(122, 78, 48);
    glBegin(GL_QUADS);
        glVertex2f(-0.845f, -0.326f);
        glVertex2f(-0.515f, -0.326f);
        glVertex2f(-0.515f, -0.268f);
        glVertex2f(-0.845f, -0.268f);
    glEnd();

    // Counter top
    glColor3ub(195, 136, 80);
    glBegin(GL_QUADS);
        glVertex2f(-0.89f, -0.255f);
        glVertex2f(-0.47f, -0.255f);
        glVertex2f(-0.50f, -0.225f);
        glVertex2f(-0.86f, -0.225f);
    glEnd();

    // ==========================================
    // THREE REALISTIC CLAY POTS ON THE COUNTER
    // ==========================================
    glColor3ub(178, 88, 46);
    circleFill(-0.80f, -0.205f, 0.026f);
    circleFill(-0.68f, -0.205f, 0.026f);
    circleFill(-0.56f, -0.205f, 0.026f);
    glColor3ub(135, 62, 32);
    glBegin(GL_QUADS);
        glVertex2f(-0.808f, -0.182f); glVertex2f(-0.792f, -0.182f); glVertex2f(-0.794f, -0.172f); glVertex2f(-0.806f, -0.172f);
        glVertex2f(-0.688f, -0.182f); glVertex2f(-0.672f, -0.182f); glVertex2f(-0.674f, -0.172f); glVertex2f(-0.686f, -0.172f);
        glVertex2f(-0.568f, -0.182f); glVertex2f(-0.552f, -0.182f); glVertex2f(-0.554f, -0.172f); glVertex2f(-0.566f, -0.172f);
    glEnd();
    glColor3ub(212, 124, 78);
    circleFill(-0.804f, -0.197f, 0.0055f);
    circleFill(-0.684f, -0.197f, 0.0055f);
    circleFill(-0.564f, -0.197f, 0.0055f);
    glColor3ub(103, 58, 37);
    circleLine(-0.80f, -0.205f, 0.026f);
    circleLine(-0.68f, -0.205f, 0.026f);
    circleLine(-0.56f, -0.205f, 0.026f);

    // Roll-down shutter closes left market stall at night
    if (nightFactor > 0.01f) {
        GLfloat sTop = -0.075f;
        GLfloat sBot = -0.075f - 0.150f * nightFactor;
        glColor3ub(92, 98, 108);
        glBegin(GL_QUADS);
            glVertex2f(-0.86f, sTop);
            glVertex2f(-0.50f, sTop);
            glVertex2f(-0.50f, sBot);
            glVertex2f(-0.86f, sBot);
        glEnd();
        glColor3ub(64, 70, 78);
        glLineWidth(1.2f);
        glBegin(GL_LINES);
        for (GLfloat y = sTop - 0.022f; y > sBot + 0.008f; y -= 0.022f) {
            glVertex2f(-0.86f, y); glVertex2f(-0.50f, y);
        }
        glEnd();
        glColor3ub(54, 58, 66);
        glBegin(GL_QUADS);
            glVertex2f(-0.86f, sBot + 0.010f);
            glVertex2f(-0.50f, sBot + 0.010f);
            glVertex2f(-0.50f, sBot);
            glVertex2f(-0.86f, sBot);
        glEnd();
        glLineWidth(1.0f);
        if (nightFactor > 0.65f) {
            glColor3ub(135, 32, 32);
            glBegin(GL_QUADS);
                glVertex2f(-0.725f, -0.130f); glVertex2f(-0.635f, -0.130f);
                glVertex2f(-0.635f, -0.172f); glVertex2f(-0.725f, -0.172f);
            glEnd();
            glColor3ub(240, 235, 225);
            glRasterPos2f(-0.713f, -0.158f);
            const char cls[] = "CLOSED";
            for (int c = 0; cls[c] != '\0'; c++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, cls[c]);
        }
    }


    // Left Pillar

    // ==============================



    glColor3ub(128, 84, 51);



    glBegin(GL_POLYGON);

        glVertex2f(-0.36f, -0.22f);

        glVertex2f(-0.36f,  0.40f);

        glVertex2f(-0.38f,  0.42f);

        glVertex2f(-0.40f,  0.42f);

        glVertex2f(-0.42f,  0.40f);

        glVertex2f(-0.42f, -0.22f);

    glEnd();





    // ==============================

    // Right Pillar

    // ==============================



    glColor3ub(128, 84, 51);



    glBegin(GL_POLYGON);

        glVertex2f(0.20f, -0.22f);

        glVertex2f(0.20f,  0.40f);

        glVertex2f(0.18f,  0.42f);

        glVertex2f(0.16f,  0.42f);

        glVertex2f(0.14f,  0.40f);

        glVertex2f(0.14f, -0.22f);

    glEnd();





    // ==============================

    // Banner Cloth

    // ==============================



    glColor3ub(255, 227, 161);



    glBegin(GL_QUADS);



        // Left Section

        glVertex2f(-0.36f, 0.24f);

        glVertex2f(-0.24f, 0.22f);

        glVertex2f(-0.24f, 0.36f);

        glVertex2f(-0.36f, 0.40f);



        // Middle Section

        glVertex2f(-0.24f, 0.22f);

        glVertex2f( 0.02f, 0.22f);

        glVertex2f( 0.02f, 0.36f);

        glVertex2f(-0.24f, 0.36f);



        // Right Section

        glVertex2f(0.02f, 0.22f);

        glVertex2f(0.14f, 0.24f);

        glVertex2f(0.14f, 0.40f);

        glVertex2f(0.02f, 0.36f);



    glEnd();





    // ==============================

    // Banner Border

    // ==============================



    glColor3ub(166, 107, 51);

    glLineWidth(2.0f);



    glBegin(GL_LINE_LOOP);

        glVertex2f( 0.14f, 0.24f);

        glVertex2f( 0.14f, 0.40f);

        glVertex2f( 0.02f, 0.36f);

        glVertex2f(-0.24f, 0.36f);

        glVertex2f(-0.36f, 0.40f);

        glVertex2f(-0.36f, 0.24f);

        glVertex2f(-0.24f, 0.22f);

        glVertex2f( 0.02f, 0.22f);

    glEnd();





    // ==============================

    // Rope Supports

    // ==============================



    glColor3ub(77, 51, 31);



    glBegin(GL_LINES);



        // Left Support

        glVertex2f(-0.40f, 0.40f);

        glVertex2f(-0.40f, 0.48f);



        // Right Support

        glVertex2f(0.14f, 0.40f);

        glVertex2f(0.14f, 0.48f);



        // Left Rope

        glVertex2f(-0.40f, 0.48f);

        glVertex2f(-0.24f, 0.46f);



        // Middle Rope

        glVertex2f(-0.24f, 0.46f);

        glVertex2f( 0.02f, 0.46f);



        // Right Rope

        glVertex2f(0.02f, 0.46f);

        glVertex2f(0.14f, 0.48f);



    glEnd();



    glLineWidth(1.0f);





    // ==============================

    // Decorative Triangular Flags

    // ==============================



    glBegin(GL_TRIANGLES);



        // Flag 1 - Red

        glColor3ub(230, 64, 51);

        glVertex2f(0.14f, 0.48f);

        glVertex2f(0.02f, 0.46f);

        glVertex2f(0.08f, 0.40f);



        // Flag 2 - Yellow

        glColor3ub(255, 199, 38);

        glVertex2f( 0.00f, 0.46f);

        glVertex2f(-0.10f, 0.46f);

        glVertex2f(-0.04f, 0.38f);



        // Flag 3 - Green

        glColor3ub(51, 166, 77);

        glVertex2f(-0.12f, 0.46f);

        glVertex2f(-0.22f, 0.46f);

        glVertex2f(-0.16f, 0.38f);



        // Flag 4 - Blue

        glColor3ub(64, 115, 217);

        glVertex2f(-0.24f, 0.46f);

        glVertex2f(-0.36f, 0.48f);

        glVertex2f(-0.30f, 0.40f);



    glEnd();





    // ==============================

    // Banner Text

    // ==============================



    glColor3ub(140, 26, 26);



    glRasterPos2f(-0.305f, 0.28f);



    const char text[] = "Village Carnival - Entry Gate";



    for(int i = 0; text[i] != '\0'; i++)

    {

        glutBitmapCharacter(

            GLUT_BITMAP_HELVETICA_18, text[i]

        );

    }





    // New coordinate-based structure and person
    drawCoordinateStructureAndPerson();
    drawPinwheelStall(); // Newly added pinwheel stall

    // ==========================================
    // THREE CARNIVAL VISITORS (moving left and right with walking bounce)
    // ==========================================
    GLfloat bob1 = 0.005f * fabs(sin(walkPhase));
    GLfloat bob2 = 0.005f * fabs(sin(walkPhase + 1.2f));
    GLfloat bob3 = 0.004f * fabs(sin(walkPhase * 1.15f + 2.4f));

    // Visitor 1 - blue shirt and trousers
    drawCarnivalHuman(human1X, -0.085f + bob1, 0.92f, 25, 75, 220, 0);

    // Visitor 2 - purple sari
    drawCarnivalHuman(human2X, -0.085f + bob2, 0.92f, 150, 30, 190, 1);

    // Visitor 3 - yellow shirt, smaller child (wears yellow raincoat when raining)
    drawCarnivalHuman(human3X, -0.265f + bob3, 0.72f, 245, 220, 20, 2);

    // ==============================
    // Green Bushes Behind the Fences (round overlapping foliage + 5-petal flowers)
    // ==============================

    // LEFT BUSH
    glColor3ub(18, 112, 35);
    circleFill(-0.96f, -0.78f, 0.105f);
    circleFill(-0.89f, -0.73f, 0.125f);
    circleFill(-0.81f, -0.74f, 0.115f);
    circleFill(-0.74f, -0.78f, 0.100f);

    glColor3ub(38, 150, 46);
    circleFill(-0.94f, -0.73f, 0.085f);
    circleFill(-0.86f, -0.68f, 0.098f);
    circleFill(-0.78f, -0.72f, 0.085f);

    glColor3ub(62, 174, 64);
    circleFill(-0.87f, -0.66f, 0.058f);
    circleFill(-0.79f, -0.69f, 0.048f);

    // RIGHT BUSH
    glColor3ub(18, 112, 35);
    circleFill(0.73f, -0.78f, 0.100f);
    circleFill(0.80f, -0.74f, 0.115f);
    circleFill(0.88f, -0.73f, 0.125f);
    circleFill(0.95f, -0.78f, 0.105f);

    glColor3ub(38, 150, 46);
    circleFill(0.76f, -0.72f, 0.085f);
    circleFill(0.84f, -0.68f, 0.098f);
    circleFill(0.92f, -0.73f, 0.085f);

    glColor3ub(62, 174, 64);
    circleFill(0.83f, -0.66f, 0.058f);
    circleFill(0.91f, -0.69f, 0.048f);

    // ==============================
    // 5-Petal Flowers on Both Bushes
    // ==============================
    const GLfloat flowerX[] = {-0.94f, -0.86f, -0.78f, -0.90f, -0.82f, 0.76f, 0.84f, 0.92f, 0.80f, 0.89f};
    const GLfloat flowerY[] = {-0.69f, -0.63f, -0.68f, -0.64f, -0.69f, -0.68f, -0.63f, -0.69f, -0.65f, -0.69f};
    const GLubyte flowerR[] = {235, 255, 255, 255, 235, 235, 255, 255, 255, 235};
    const GLubyte flowerG[] = { 48, 220, 255, 115,  48,  48, 220, 255, 115,  48};
    const GLubyte flowerB[] = { 62,  45, 255, 175,  62,  62,  45, 255, 175,  62};
    for (int f = 0; f < 10; f++) {
        glColor3ub(flowerR[f], flowerG[f], flowerB[f]);
        for (int p = 0; p < 5; p++) {
            GLfloat ang = (GLfloat)(p * 2.0 * PI / 5.0);
            circleFill(flowerX[f] + 0.0045f * cos(ang), flowerY[f] + 0.009f * sin(ang), 0.008f);
        }
        glColor3ub(255, 200, 35);
        circleFill(flowerX[f], flowerY[f], 0.0055f);
    }

    // ==============================
    // Bottom Left and Bottom Right Pointed Picket Fences
    // ==============================

    // BOTTOM LEFT FENCE
    glColor3ub(128, 70, 35);
    glBegin(GL_QUADS);
        // Horizontal rails
        glVertex2f(-1.00f, -0.79f); glVertex2f(-0.67f, -0.79f); glVertex2f(-0.67f, -0.755f); glVertex2f(-1.00f, -0.755f);
        glVertex2f(-1.00f, -0.89f); glVertex2f(-0.67f, -0.89f); glVertex2f(-0.67f, -0.855f); glVertex2f(-1.00f, -0.855f);
        glVertex2f(-1.00f, -0.98f); glVertex2f(-0.67f, -0.98f); glVertex2f(-0.67f, -0.945f); glVertex2f(-1.00f, -0.945f);
        // Vertical pickets
        glVertex2f(-0.98f, -0.99f); glVertex2f(-0.945f, -0.99f); glVertex2f(-0.945f, -0.72f); glVertex2f(-0.98f, -0.72f);
        glVertex2f(-0.85f, -0.99f); glVertex2f(-0.815f, -0.99f); glVertex2f(-0.815f, -0.72f); glVertex2f(-0.85f, -0.72f);
        glVertex2f(-0.72f, -0.99f); glVertex2f(-0.685f, -0.99f); glVertex2f(-0.685f, -0.72f); glVertex2f(-0.72f, -0.72f);
    glEnd();
    glColor3ub(148, 86, 46);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.98f, -0.72f); glVertex2f(-0.945f, -0.72f); glVertex2f(-0.9625f, -0.685f);
        glVertex2f(-0.85f, -0.72f); glVertex2f(-0.815f, -0.72f); glVertex2f(-0.8325f, -0.685f);
        glVertex2f(-0.72f, -0.72f); glVertex2f(-0.685f, -0.72f); glVertex2f(-0.7025f, -0.685f);
    glEnd();

    // BOTTOM RIGHT FENCE
    glColor3ub(128, 70, 35);
    glBegin(GL_QUADS);
        // Horizontal rails
        glVertex2f(0.66f, -0.79f); glVertex2f(1.00f, -0.79f); glVertex2f(1.00f, -0.755f); glVertex2f(0.66f, -0.755f);
        glVertex2f(0.66f, -0.89f); glVertex2f(1.00f, -0.89f); glVertex2f(1.00f, -0.855f); glVertex2f(0.66f, -0.855f);
        glVertex2f(0.66f, -0.98f); glVertex2f(1.00f, -0.98f); glVertex2f(1.00f, -0.945f); glVertex2f(0.66f, -0.945f);
        // Vertical pickets
        glVertex2f(0.67f, -0.99f); glVertex2f(0.705f, -0.99f); glVertex2f(0.705f, -0.72f); glVertex2f(0.67f, -0.72f);
        glVertex2f(0.815f, -0.99f); glVertex2f(0.85f, -0.99f); glVertex2f(0.85f, -0.72f); glVertex2f(0.815f, -0.72f);
        glVertex2f(0.945f, -0.99f); glVertex2f(0.98f, -0.99f); glVertex2f(0.98f, -0.72f); glVertex2f(0.945f, -0.72f);
    glEnd();
    glColor3ub(148, 86, 46);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.67f, -0.72f); glVertex2f(0.705f, -0.72f); glVertex2f(0.6875f, -0.685f);
        glVertex2f(0.815f, -0.72f); glVertex2f(0.85f, -0.72f); glVertex2f(0.8325f, -0.685f);
        glVertex2f(0.945f, -0.72f); glVertex2f(0.98f, -0.72f); glVertex2f(0.9625f, -0.685f);
    glEnd();

    // ==============================
    // Night Transition Overlay, Moon, Stars, & Warm Carnival Lights
    // ==============================
    if (nightFactor > 0.01f) {
        // Ambient night darkening over the scene
        glColor4f(0.02f, 0.04f, 0.14f, 0.48f * nightFactor);
        glBegin(GL_QUADS);
            glVertex2f(-1.0f, -1.0f);
            glVertex2f( 1.0f, -1.0f);
            glVertex2f( 1.0f,  1.0f);
            glVertex2f(-1.0f,  1.0f);
        glEnd();

        // Twinkling stars in upper sky
        for (int s = 0; s < 36; s++) {
            GLfloat sx = -0.96f + ((s * 173 + 37) % 192) / 100.0f;
            GLfloat sy =  0.34f + ((s * 97 + 13) % 62) / 100.0f;
            if ((sx > 0.72f && sy > 0.68f)) continue;
            GLfloat twinkle = 0.65f + 0.35f * sin(walkPhase * 0.4f + s * 1.1f);
            glColor4ub(240, 246, 255, (GLubyte)(235.0f * nightFactor * twinkle * (1.0f - 0.7f * rainFactor)));
            circleFill(sx, sy, (s % 3 == 0) ? 0.0055f : 0.0038f);
        }

        // Glowing moon rising smoothly
        GLfloat moonVis = nightFactor * (1.0f - 0.45f * rainFactor);
        GLfloat moonY = 0.55f + 0.25f * nightFactor;
        glColor4ub(190, 215, 255, (GLubyte)(45.0f * moonVis));
        circleFill(0.84f, moonY, 0.145f);
        glColor4ub(215, 232, 255, (GLubyte)(95.0f * moonVis));
        circleFill(0.84f, moonY, 0.112f);
        glColor4ub(242, 246, 255, (GLubyte)(255.0f * moonVis));
        circleFill(0.84f, moonY, 0.085f);
        glColor4ub(210, 222, 240, (GLubyte)(140.0f * moonVis));
        circleFill(0.855f, moonY + 0.018f, 0.016f);
        circleFill(0.822f, moonY - 0.022f, 0.012f);

        // Warm glowing house windows at night
        GLubyte winA = (GLubyte)(220.0f * nightFactor);
        glColor4ub(255, 218, 110, winA);
        glBegin(GL_QUADS);
            glVertex2f(-0.318f, -0.078f); glVertex2f(-0.282f, -0.078f); glVertex2f(-0.282f, -0.042f); glVertex2f(-0.318f, -0.042f);
            glVertex2f(-0.031f, -0.041f); glVertex2f(-0.013f, -0.041f); glVertex2f(-0.013f, -0.015f); glVertex2f(-0.031f, -0.015f);
            glVertex2f( 0.053f, -0.041f); glVertex2f( 0.071f, -0.041f); glVertex2f( 0.071f, -0.015f); glVertex2f( 0.053f, -0.015f);
        glEnd();

        // Warm carnival lights along Entry Gate and Ferris Wheel (all shops are closed at night)
        const GLfloat bulbX[] = {
            -0.36f, -0.26f, -0.16f, -0.06f, 0.04f, 0.14f
        };
        const GLfloat bulbY[] = {
             0.47f,  0.46f,  0.46f,  0.46f,  0.46f,  0.47f
        };
        for (int b = 0; b < 6; b++) {
            glColor4ub(255, 225, 110, (GLubyte)(95.0f * nightFactor));
            circleFill(bulbX[b], bulbY[b], 0.016f);
            glColor4ub(255, 245, 185, (GLubyte)(245.0f * nightFactor));
            circleFill(bulbX[b], bulbY[b], 0.007f);
        }
        // Ferris wheel hub & rotating cabin glow
        glColor4ub(255, 220, 100, (GLubyte)(105.0f * nightFactor));
        circleFill(0.54f, 0.44f, 0.030f);
        for (int k = 0; k < 8; k++) {
            GLfloat a = wheelAngle + (GLfloat)(k * PI / 4.0);
            GLfloat cx = 0.54f + 0.14f * cos(a);
            GLfloat cy = 0.44f + 0.28f * sin(a);
            glColor4ub(255, 225, 115, (GLubyte)(165.0f * nightFactor));
            circleFill(cx, cy - 0.044f, 0.011f);
        }
    }

    // ==============================
    // Rain Effect (Press N to start/stop)
    // ==============================
    if (rainFactor > 0.01f) {
        // Subtle cool rain mist
        glColor4f(0.32f, 0.38f, 0.48f, 0.16f * rainFactor);
        glBegin(GL_QUADS);
            glVertex2f(-1.0f, -1.0f);
            glVertex2f( 1.0f, -1.0f);
            glVertex2f( 1.0f,  1.0f);
            glVertex2f(-1.0f,  1.0f);
        glEnd();

        glLineWidth(1.3f);
        glBegin(GL_LINES);
        for (int i = 0; i < 160; i++) {
            GLfloat rx = -1.0f + ((i * 73 + 19) % 200) / 100.0f;
            GLfloat base = ((i * 137 + 41) % 200) / 100.0f;
            GLfloat ry = 1.05f - fmod(base + rainOffset * (0.9f + (i % 3) * 0.15f), 2.1f);
            rx -= (1.05f - ry) * 0.12f;
            if (rx < -1.05f) rx += 2.1f;

            glColor4f(0.76f, 0.88f, 1.00f, 0.58f * rainFactor);
            glVertex2f(rx, ry);
            glVertex2f(rx - 0.012f, ry - 0.065f);

            // Small centered splash ripple on the ground
            if (ry < -0.25f && (i % 4 == 0)) {
                glColor4f(0.84f, 0.92f, 1.00f, 0.35f * rainFactor);
                glVertex2f(rx - 0.020f, ry - 0.066f);
                glVertex2f(rx - 0.004f, ry - 0.066f);
            }
        }
        glEnd();
        glLineWidth(1.0f);
    }

   glutSwapBuffers();

}

void keyboard(unsigned char key, int x, int y) {
    if (key == 'm' || key == 'M') {
        isNight = !isNight;
    } else if (key == 'n' || key == 'N') {
        isRaining = !isRaining;
    }
}

void specialKeys(int key, int x, int y) {
    if (key == GLUT_KEY_UP) {
        if (wheelSpeed < 3) wheelSpeed++;
    } else if (key == GLUT_KEY_DOWN) {
        if (wheelSpeed > -3) wheelSpeed--;
    }
}

void timer(int value) {
    // Rotate Ferris wheel based on speed multiplier (-3x to +3x)
    wheelAngle += wheelSpeed * 0.010f;

    // Move the three carnival visitors smoothly left and right
    walkPhase += 0.14f;

    human1X += 0.0018f * human1Dir;
    if (human1X > -0.08f) { human1X = -0.08f; human1Dir = -1.0f; }
    if (human1X < -0.42f) { human1X = -0.42f; human1Dir =  1.0f; }

    human2X += 0.0015f * human2Dir;
    if (human2X >  0.34f) { human2X =  0.34f; human2Dir = -1.0f; }
    if (human2X <  0.00f) { human2X =  0.00f; human2Dir =  1.0f; }

    human3X += 0.0021f * human3Dir;
    if (human3X >  0.72f) { human3X =  0.72f; human3Dir = -1.0f; }
    if (human3X <  0.40f) { human3X =  0.40f; human3Dir =  1.0f; }

    // Smooth Day <-> Night transition
    if (isNight && nightFactor < 1.0f) {
        nightFactor += 0.025f;
        if (nightFactor > 1.0f) nightFactor = 1.0f;
    } else if (!isNight && nightFactor > 0.0f) {
        nightFactor -= 0.025f;
        if (nightFactor < 0.0f) nightFactor = 0.0f;
    }

    // Smooth Rain On/Off transition
    if (isRaining && rainFactor < 1.0f) {
        rainFactor += 0.04f;
        if (rainFactor > 1.0f) rainFactor = 1.0f;
    } else if (!isRaining && rainFactor > 0.0f) {
        rainFactor -= 0.04f;
        if (rainFactor < 0.0f) rainFactor = 0.0f;
    }
    if (rainFactor > 0.0f) {
        rainOffset += 0.038f;
        if (rainOffset > 2.1f) rainOffset -= 2.1f;
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}







int main(int argc, char** argv) {

   glutInit(&argc, argv);

   glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_MULTISAMPLE);

   glutInitWindowSize(1200, 600);

   glutInitWindowPosition(50, 50);

   glutCreateWindow("Computer Graphics Project - Village Carnival");

   glEnable(GL_BLEND);

   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

   glEnable(GL_LINE_SMOOTH);

   glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

   glEnable(GL_POINT_SMOOTH);

   glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);

   glShadeModel(GL_SMOOTH);

   glutDisplayFunc(display);

   glutKeyboardFunc(keyboard);

   glutSpecialFunc(specialKeys);

   glutTimerFunc(16, timer, 0);

   glutMainLoop();

   return 0;

}


