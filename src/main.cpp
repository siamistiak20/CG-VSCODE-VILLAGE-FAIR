#include<cstdio>

#include <GL/gl.h>

#include <GL/glut.h>

#include <math.h>



#define PI 3.14159265358979323846



// Outlined Circle

void circleLine(GLfloat x, GLfloat y, GLfloat radius)

{

    int i;

    int lineAmount = 100;

    GLfloat twicePi = 2.0f * PI;



    glBegin(GL_LINE_LOOP);



    for(i = 0; i <= lineAmount; i++)

    {

        glVertex2f(

            x + (radius * cos(i * twicePi / lineAmount)),

            y + (radius * sin(i * twicePi / lineAmount))

        );

    }



    glEnd();

}



// Filled Circle

void circleFill(GLfloat x, GLfloat y, GLfloat radius)

{

    int i;

    int triangleAmount = 20;

    GLfloat twicePi = 2.0f * PI;



    glBegin(GL_TRIANGLE_FAN);



    glVertex2f(x, y);



    for(i = 0; i <= triangleAmount; i++)

    {

        glVertex2f(

            x + (radius * cos(i * twicePi / triangleAmount)),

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

    // Head and neck
    glColor3ub(232, 177, 132);
    circleFill(-0.30f, -0.195f, 0.045f);

    // Hair cap
    glColor3ub(25, 20, 18);
    glBegin(GL_POLYGON);
        glVertex2f(-0.345f, -0.185f);
        glVertex2f(-0.340f, -0.158f);
        glVertex2f(-0.318f, -0.145f);
        glVertex2f(-0.287f, -0.145f);
        glVertex2f(-0.260f, -0.165f);
        glVertex2f(-0.257f, -0.184f);
        glVertex2f(-0.278f, -0.174f);
        glVertex2f(-0.312f, -0.171f);
    glEnd();

    // Woman's tied-back hair bun
    if (style == 1) {
        circleFill(-0.350f, -0.170f, 0.035f);
    }

    // Ears and face details
    glColor3ub(232, 177, 132);
    circleFill(-0.345f, -0.198f, 0.010f);
    circleFill(-0.255f, -0.198f, 0.010f);
    glColor3ub(30, 25, 22);
    circleFill(-0.316f, -0.197f, 0.004f);
    circleFill(-0.284f, -0.197f, 0.004f);

    // Neck
    glColor3ub(232, 177, 132);
    glBegin(GL_QUADS);
        glVertex2f(-0.315f, -0.232f);
        glVertex2f(-0.285f, -0.232f);
        glVertex2f(-0.285f, -0.265f);
        glVertex2f(-0.315f, -0.265f);
    glEnd();

    // Shirt / upper body
    glColor3ub(shirtR, shirtG, shirtB);
    glBegin(GL_POLYGON);
        glVertex2f(-0.315f, -0.255f);
        glVertex2f(-0.285f, -0.255f);
        glVertex2f(-0.245f, -0.280f);
        glVertex2f(-0.240f, -0.425f);
        glVertex2f(-0.260f, -0.465f);
        glVertex2f(-0.340f, -0.465f);
        glVertex2f(-0.365f, -0.425f);
        glVertex2f(-0.360f, -0.280f);
    glEnd();

    // Neckline
    glColor3ub(245, 230, 205);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.318f, -0.255f);
        glVertex2f(-0.282f, -0.255f);
        glVertex2f(-0.300f, -0.285f);
    glEnd();

    // Arms and hands
    glColor3ub(232, 177, 132);
    glBegin(GL_POLYGON);
        glVertex2f(-0.360f, -0.280f);
        glVertex2f(-0.382f, -0.300f);
        glVertex2f(-0.420f, -0.405f);
        glVertex2f(-0.402f, -0.425f);
        glVertex2f(-0.375f, -0.405f);
        glVertex2f(-0.340f, -0.330f);
    glEnd();
    circleFill(-0.411f, -0.416f, 0.018f);

    glBegin(GL_POLYGON);
        glVertex2f(-0.240f, -0.280f);
        glVertex2f(-0.218f, -0.300f);
        glVertex2f(-0.185f, -0.405f);
        glVertex2f(-0.202f, -0.425f);
        glVertex2f(-0.228f, -0.405f);
        glVertex2f(-0.260f, -0.330f);
    glEnd();
    circleFill(-0.194f, -0.416f, 0.018f);

    if (style == 1) {
        // Long colourful sari skirt, with a gold diagonal border
        glColor3ub(145, 28, 190);
        glBegin(GL_POLYGON);
            glVertex2f(-0.340f, -0.445f);
            glVertex2f(-0.260f, -0.445f);
            glVertex2f(-0.205f, -0.665f);
            glVertex2f(-0.435f, -0.665f);
        glEnd();
        glColor3ub(255, 205, 45);
        glLineWidth(3.0f);
        glBegin(GL_LINES);
            glVertex2f(-0.270f, -0.470f);
            glVertex2f(-0.410f, -0.640f);
            glVertex2f(-0.435f, -0.665f);
            glVertex2f(-0.205f, -0.665f);
        glEnd();
        glLineWidth(1.0f);
        // Feet visible below the sari
        glColor3ub(48, 32, 25);
        glBegin(GL_QUADS);
            glVertex2f(-0.405f, -0.665f);
            glVertex2f(-0.365f, -0.665f);
            glVertex2f(-0.355f, -0.685f);
            glVertex2f(-0.420f, -0.685f);
            glVertex2f(-0.245f, -0.665f);
            glVertex2f(-0.205f, -0.665f);
            glVertex2f(-0.190f, -0.685f);
            glVertex2f(-0.255f, -0.685f);
        glEnd();
    } else {
        // Two trouser legs
        glColor3ub(42, 62, 115);
        glBegin(GL_QUADS);
            glVertex2f(-0.345f, -0.450f);
            glVertex2f(-0.300f, -0.450f);
            glVertex2f(-0.315f, -0.625f);
            glVertex2f(-0.355f, -0.625f);

            glVertex2f(-0.300f, -0.450f);
            glVertex2f(-0.255f, -0.450f);
            glVertex2f(-0.235f, -0.625f);
            glVertex2f(-0.275f, -0.625f);
        glEnd();

        // Shoes
        glColor3ub(35, 27, 23);
        glBegin(GL_QUADS);
            glVertex2f(-0.360f, -0.620f);
            glVertex2f(-0.315f, -0.620f);
            glVertex2f(-0.305f, -0.650f);
            glVertex2f(-0.375f, -0.650f);

            glVertex2f(-0.275f, -0.620f);
            glVertex2f(-0.235f, -0.620f);
            glVertex2f(-0.215f, -0.650f);
            glVertex2f(-0.280f, -0.650f);
        glEnd();
    }

    // Shirt buttons
    glColor3ub(245, 220, 170);
    circleFill(-0.300f, -0.315f, 0.004f);
    circleFill(-0.300f, -0.345f, 0.004f);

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
    // Back wall of the stall
    glColor3ub(222, 184, 135);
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

    // Roof: one continuous, properly ordered polygon
    glColor3ub(190, 45, 38);
    glBegin(GL_POLYGON);
        glVertex2f(0.055f, -0.055f);
        glVertex2f(0.125f,  0.105f);
        glVertex2f(0.335f,  0.105f);
        glVertex2f(0.405f, -0.055f);
    glEnd();

    // Roof fascia / bottom beam
    glColor3ub(112, 65, 38);
    glBegin(GL_QUADS);
        glVertex2f(0.075f, -0.055f);
        glVertex2f(0.385f, -0.055f);
        glVertex2f(0.385f, -0.085f);
        glVertex2f(0.075f, -0.085f);
    glEnd();

    // Colourful triangular flags added to this previously undecorated stall
    // Rope under the roof beam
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

    // Small stall owner: round head and compact coloured body.
    glColor3ub(255, 210, 160);
    circleFill(0.235f, -0.155f, 0.018f);
    glColor3ub(45, 155, 90);
    glBegin(GL_QUADS);
        glVertex2f(0.210f, -0.177f);
        glVertex2f(0.260f, -0.177f);
        glVertex2f(0.260f, -0.242f);
        glVertex2f(0.210f, -0.242f);
    glEnd();

    // Counter top (shelf)
    glColor3ub(185, 126, 72);
    glBegin(GL_QUADS);
        glVertex2f(0.065f, -0.225f);
        glVertex2f(0.395f, -0.225f);
        glVertex2f(0.375f, -0.255f);
        glVertex2f(0.085f, -0.255f);
    glEnd();

    // Counter front panel
    glColor3ub(105, 65, 39);
    glBegin(GL_QUADS);
        glVertex2f(0.105f, -0.255f);
        glVertex2f(0.355f, -0.255f);
        glVertex2f(0.355f, -0.34f);
        glVertex2f(0.105f, -0.34f);
    glEnd();

    // Bottom base / foot rail
    glColor3ub(91, 54, 34);
    glBegin(GL_QUADS);
        glVertex2f(0.075f, -0.34f);
        glVertex2f(0.385f, -0.34f);
        glVertex2f(0.365f, -0.365f);
        glVertex2f(0.095f, -0.365f);
    glEnd();

    // Small colourful goods displayed on the counter
    glColor3ub(176, 91, 48);
    circleFill(0.17f, -0.205f, 0.022f);
    circleFill(0.24f, -0.205f, 0.022f);
    circleFill(0.31f, -0.205f, 0.022f);

    glColor3ub(103, 58, 37);
    circleLine(0.17f, -0.205f, 0.022f);
    circleLine(0.24f, -0.205f, 0.022f);
    circleLine(0.31f, -0.205f, 0.022f);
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

    // Simple stall owner, matching the supplied reference image:
    // a round head and a blue upper-body rectangle behind the counter.
    glColor3ub(255, 210, 160);
    circleFill(-0.10f, 0.005f, 0.026f);
    glColor3ub(35, 95, 235);
    glBegin(GL_QUADS);
        glVertex2f(-0.137f, -0.028f);
        glVertex2f(-0.063f, -0.028f);
        glVertex2f(-0.063f, -0.095f);
        glVertex2f(-0.137f, -0.095f);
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

    // Pinwheel 1 - yellow and red blades
    glBegin(GL_TRIANGLES);
        glColor3ub(255, 210, 25);
        glVertex2f(-0.16f, 0.015f);
        glVertex2f(-0.22f, 0.055f);
        glVertex2f(-0.18f, 0.005f);
        glVertex2f(-0.16f, 0.015f);
        glVertex2f(-0.12f, 0.075f);
        glVertex2f(-0.14f, 0.015f);
        glColor3ub(225, 45, 45);
        glVertex2f(-0.16f, 0.015f);
        glVertex2f(-0.10f,-0.025f);
        glVertex2f(-0.15f, 0.005f);
        glVertex2f(-0.16f, 0.015f);
        glVertex2f(-0.20f,-0.045f);
        glVertex2f(-0.17f, 0.005f);

        // Pinwheel 2 - blue and red blades
        glColor3ub(45, 150, 225);
        glVertex2f(0.00f, 0.015f);
        glVertex2f(-0.06f, 0.055f);
        glVertex2f(-0.02f, 0.005f);
        glVertex2f(0.00f, 0.015f);
        glVertex2f(0.04f, 0.075f);
        glVertex2f(0.02f, 0.015f);
        glColor3ub(220, 55, 55);
        glVertex2f(0.00f, 0.015f);
        glVertex2f(0.06f,-0.025f);
        glVertex2f(0.01f, 0.005f);
        glVertex2f(0.00f, 0.015f);
        glVertex2f(-0.04f,-0.045f);
        glVertex2f(-0.01f, 0.005f);

        // Pinwheel 3 - yellow and red blades
        glColor3ub(255, 210, 25);
        glVertex2f(0.16f, 0.015f);
        glVertex2f(0.10f, 0.055f);
        glVertex2f(0.14f, 0.005f);
        glVertex2f(0.16f, 0.015f);
        glVertex2f(0.20f, 0.075f);
        glVertex2f(0.18f, 0.015f);
        glColor3ub(225, 45, 45);
        glVertex2f(0.16f, 0.015f);
        glVertex2f(0.22f,-0.025f);
        glVertex2f(0.17f, 0.005f);
        glVertex2f(0.16f, 0.015f);
        glVertex2f(0.12f,-0.045f);
        glVertex2f(0.15f, 0.005f);
    glEnd();

    // Pinwheel centers
    glColor3ub(255, 230, 100);
    circleFill(-0.16f, 0.015f, 0.009f);
    circleFill( 0.00f, 0.015f, 0.009f);
    circleFill( 0.16f, 0.015f, 0.009f);

    glPopMatrix();
}



// House-1 and House-2
// C++ OpenGL / GLUT

void house1()
{
    // House-1 Body
    glColor3f(1.0f, 0.85f, 0.60f);
    glBegin(GL_QUADS);
        glVertex2f(-0.18f, -0.12f);
        glVertex2f(-0.18f,  0.00f);
        glVertex2f(-0.34f,  0.00f);
        glVertex2f(-0.34f, -0.12f);
    glEnd();

    // House-1 Door
    glColor3f(0.55f, 0.35f, 0.18f);
    glBegin(GL_QUADS);
        glVertex2f(-0.22f, -0.12f);
        glVertex2f(-0.22f, -0.06f);
        glVertex2f(-0.26f, -0.06f);
        glVertex2f(-0.26f, -0.12f);
    glEnd();

    // House-1 Window 1
    glColor3f(0.55f, 0.35f, 0.18f);
    glBegin(GL_QUADS);
        glVertex2f(-0.28f, -0.08f);
        glVertex2f(-0.28f, -0.04f);
        glVertex2f(-0.32f, -0.04f);
        glVertex2f(-0.32f, -0.08f);
    glEnd();


    // House-1 Roof (Shade)
    glColor3f(0.60f, 0.42f, 0.26f);
    glBegin(GL_QUADS);
        glVertex2f(-0.16f, 0.00f);
        glVertex2f(-0.22f, 0.08f);
        glVertex2f(-0.32f, 0.08f);
        glVertex2f(-0.36f, 0.00f);
    glEnd();
}

void house2()
{
    // House-2 Body
    glColor3f(1.0f, 0.85f, 0.60f);
    glBegin(GL_QUADS);
        glVertex2f( 0.08f, -0.10f);
        glVertex2f( 0.08f,  0.00f);
        glVertex2f(-0.04f,  0.00f);
        glVertex2f(-0.04f, -0.10f);
    glEnd();

    // House-2 Door
    glColor3f(0.55f, 0.35f, 0.18f);
    glBegin(GL_QUADS);
        glVertex2f(0.04f, -0.10f);
        glVertex2f(0.04f, -0.04f);
        glVertex2f(0.00f, -0.04f);
        glVertex2f(0.00f, -0.10f);
    glEnd();

    // House-2 Windows
    glColor3f(0.55f, 0.35f, 0.18f);
    glBegin(GL_QUADS);
        // Left window
        glVertex2f(-0.01f, -0.04f);
        glVertex2f(-0.01f, -0.01f);
        glVertex2f(-0.035f, -0.01f);
        glVertex2f(-0.035f, -0.04f);

        // Right window
        glVertex2f(0.075f, -0.04f);
        glVertex2f(0.075f, -0.01f);
        glVertex2f(0.05f, -0.01f);
        glVertex2f(0.05f, -0.04f);
    glEnd();

    // House-2 Roof (Shade)
    glColor3f(0.60f, 0.42f, 0.26f);
    glBegin(GL_QUADS);
        glVertex2f( 0.10f, 0.00f);
        glVertex2f( 0.06f, 0.06f);
        glVertex2f(-0.04f, 0.06f);
        glVertex2f(-0.06f, 0.00f);
    glEnd();
}

void display() {

   glClear(GL_COLOR_BUFFER_BIT);

   glLoadIdentity();

   glClearColor(0.0f, 0.0f, 0.0f, 1.0f);



   glBegin(GL_QUADS);



        // Bottom Left - Light Sky Blue

        glColor3f(0.72f, 0.89f, 1.0f);

        glVertex2f(-1.0f, -0.1f);



        // Bottom Right - Pale Sky Blue

        glColor3f(0.82f, 0.94f, 1.0f);

        glVertex2f(1.0f, -0.1f);



        // Top Right - Medium Sky Blue

        glColor3f(0.35f, 0.70f, 0.95f);

        glVertex2f(1.0f, 1.0f);



        // Top Left - Deep Sky Blue

        glColor3f(0.25f, 0.60f, 0.90f);

        glVertex2f(-1.0f, 1.0f);



    glEnd();



    glColor3f(0.57f, 0.84f, 0.31f);



    glBegin(GL_QUADS);



        glVertex2f(-1.0f, -0.22f);

        glVertex2f( 1.0f, -0.22f);

        glVertex2f( 1.0f, -0.10f);

        glVertex2f(-1.0f, -0.10f);



    glEnd();

    glColor3f(1.0f, 0.81f, 0.57f);



    glBegin(GL_QUADS);



        glVertex2f(-1.0f, -1.0f);

        glVertex2f( 1.0f, -1.0f);

        glVertex2f( 1.0f, -0.22f);

        glVertex2f(-1.0f, -0.22f);



    glEnd();



    glColor3ub(255, 217, 38);

    circleFill(0.80f, 0.8f, 0.10f);



    glColor3ub(255, 255, 255);



    // ==============================

    // Cloud 1 - Upper Left

    // ==============================



    circleFill(-0.90f, 0.74f, 0.07f);

    circleFill(-0.80f, 0.78f, 0.10f);

    circleFill(-0.70f, 0.74f, 0.08f);

    circleFill(-0.62f, 0.73f, 0.06f);





    // ==============================

    // Cloud 2 - Upper Middle

    // ==============================



    circleFill(-0.28f, 0.76f, 0.08f);

    circleFill(-0.14f, 0.76f, 0.11f);

    circleFill(-0.04f, 0.76f, 0.08f);





    // ==============================

    // Cloud 3 - Middle Sky

    // ==============================



    circleFill(0.00f, 0.50f, 0.07f);

    circleFill(0.10f, 0.50f, 0.10f);

    circleFill(0.18f, 0.50f, 0.07f);



   // Mountain 1

    glColor3ub(64, 107, 56);

    glBegin(GL_TRIANGLES);

        glVertex2f(-1.00f, -0.10f);

        glVertex2f(-0.84f,  0.20f);

        glVertex2f(-0.56f, -0.10f);

    glEnd();



    // Mountain 2

    glColor3ub(82, 125, 66);

    glBegin(GL_TRIANGLES);

        glVertex2f(-0.84f, -0.10f);

        glVertex2f(-0.60f,  0.20f);

        glVertex2f(-0.34f, -0.10f);

    glEnd();



    // Mountain 3

    glColor3ub(64, 107, 56);

    glBegin(GL_TRIANGLES);

        glVertex2f(-0.54f, -0.10f);

        glVertex2f(-0.34f,  0.12f);

        glVertex2f(-0.18f, -0.10f);

    glEnd();



    // Mountain 4

    glColor3ub(82, 125, 66);

    glBegin(GL_TRIANGLES);

        glVertex2f(-0.34f, -0.10f);

        glVertex2f(-0.06f,  0.20f);

        glVertex2f( 0.16f, -0.10f);

    glEnd();



    // Mountain 5

    glColor3ub(64, 107, 56);

    glBegin(GL_TRIANGLES);

        glVertex2f(-0.02f, -0.10f);

        glVertex2f( 0.20f,  0.06f);

        glVertex2f( 0.34f, -0.10f);

    glEnd();



    // Mountain 6

    glColor3ub(82, 125, 66);

    glBegin(GL_TRIANGLES);

        glVertex2f(0.18f, -0.10f);

        glVertex2f(0.36f,  0.04f);

        glVertex2f(0.54f, -0.10f);

    glEnd();



    // Mountain 7

    glColor3ub(64, 107, 56);

    glBegin(GL_TRIANGLES);

        glVertex2f(0.36f, -0.10f);

        glVertex2f(0.64f,  0.06f);

        glVertex2f(0.80f, -0.10f);

    glEnd();



    // Mountain 8

    glColor3ub(82, 125, 66);

    glBegin(GL_TRIANGLES);

        glVertex2f(0.68f, -0.10f);

        glVertex2f(0.94f,  0.06f);

        glVertex2f(1.10f, -0.10f);

    glEnd();



    // Draw the two small houses in the village background.
    house1();
    house2();


    // ==============================

    // Supporting Pillars

    // ==============================



    glColor3ub(128, 87, 54);



    // Left Pillar

    glBegin(GL_QUADS);

        glVertex2f(0.30f, -0.10f);

        glVertex2f(0.34f, -0.10f);

        glVertex2f(0.48f,  0.34f);

        glVertex2f(0.44f,  0.34f);

    glEnd();



    // Right Pillar

    glBegin(GL_QUADS);

        glVertex2f(0.62f, -0.10f);

        glVertex2f(0.66f, -0.10f);

        glVertex2f(0.56f,  0.34f);

        glVertex2f(0.52f,  0.34f);

    glEnd();





    // ==============================

    // Four Arms

    // ==============================



    glColor3ub(166, 117, 66);



    // Right Upper Arm

    glBegin(GL_QUADS);

        glVertex2f(0.56f, 0.48f);

        glVertex2f(0.56f, 0.50f);

        glVertex2f(0.72f, 0.66f);

        glVertex2f(0.72f, 0.64f);

    glEnd();



    // Right Lower Arm

    glBegin(GL_QUADS);

        glVertex2f(0.56f, 0.42f);

        glVertex2f(0.56f, 0.40f);

        glVertex2f(0.72f, 0.24f);

        glVertex2f(0.72f, 0.26f);

    glEnd();



    // Left Upper Arm

    glBegin(GL_QUADS);

        glVertex2f(0.44f, 0.48f);

        glVertex2f(0.44f, 0.50f);

        glVertex2f(0.28f, 0.66f);

        glVertex2f(0.28f, 0.64f);

    glEnd();



    // Left Lower Arm

    glBegin(GL_QUADS);

        glVertex2f(0.44f, 0.42f);

        glVertex2f(0.44f, 0.40f);

        glVertex2f(0.28f, 0.24f);

        glVertex2f(0.28f, 0.26f);

    glEnd();





    // ==============================

    // Central Circle

    // ==============================



    glColor3ub(214, 161, 71);

    circleFill(0.50f, 0.42f, 0.09f);



    // Circle Outline

    glColor3ub(107, 69, 36);

    circleLine(0.50f, 0.42f, 0.09f);



    // Small Central Axle

    circleFill(0.50f, 0.42f, 0.012f);





    // ==============================

    // Right Upper Cabin

    // ==============================



    // Roof

    glColor3ub(56, 122, 158);

    glBegin(GL_TRIANGLES);

        glVertex2f(0.72f, 0.66f);

        glVertex2f(0.78f, 0.62f);

        glVertex2f(0.66f, 0.62f);

    glEnd();



    // Left and Right Supports

    glColor3ub(128, 87, 54);

    glBegin(GL_QUADS);

        glVertex2f(0.68f, 0.62f);

        glVertex2f(0.70f, 0.62f);

        glVertex2f(0.70f, 0.58f);

        glVertex2f(0.68f, 0.58f);



        glVertex2f(0.74f, 0.62f);

        glVertex2f(0.76f, 0.62f);

        glVertex2f(0.76f, 0.58f);

        glVertex2f(0.74f, 0.58f);

    glEnd();



    // Cabin Body

    glColor3ub(230, 179, 77);

    glBegin(GL_POLYGON);

        glVertex2f(0.76f, 0.58f);

        glVertex2f(0.76f, 0.54f);

        glVertex2f(0.74f, 0.52f);

        glVertex2f(0.70f, 0.52f);

        glVertex2f(0.68f, 0.54f);

        glVertex2f(0.68f, 0.58f);

    glEnd();





    // ==============================

    // Right Lower Cabin

    // ==============================



    // Roof

    glColor3ub(214, 89, 77);

    glBegin(GL_TRIANGLES);

        glVertex2f(0.72f, 0.26f);

        glVertex2f(0.78f, 0.22f);

        glVertex2f(0.66f, 0.22f);

    glEnd();



    // Left and Right Supports

    glColor3ub(128, 87, 54);

    glBegin(GL_QUADS);

        glVertex2f(0.68f, 0.22f);

        glVertex2f(0.70f, 0.22f);

        glVertex2f(0.70f, 0.18f);

        glVertex2f(0.68f, 0.18f);



        glVertex2f(0.74f, 0.22f);

        glVertex2f(0.76f, 0.22f);

        glVertex2f(0.76f, 0.18f);

        glVertex2f(0.74f, 0.18f);

    glEnd();



    // Cabin Body

    glColor3ub(230, 179, 77);

    glBegin(GL_POLYGON);

        glVertex2f(0.76f, 0.18f);

        glVertex2f(0.76f, 0.14f);

        glVertex2f(0.74f, 0.12f);

        glVertex2f(0.70f, 0.12f);

        glVertex2f(0.68f, 0.14f);

        glVertex2f(0.68f, 0.18f);

    glEnd();





    // ==============================

    // Left Lower Cabin

    // ==============================



    // Roof

    glColor3ub(56, 122, 158);

    glBegin(GL_TRIANGLES);

        glVertex2f(0.28f, 0.26f);

        glVertex2f(0.34f, 0.22f);

        glVertex2f(0.22f, 0.22f);

    glEnd();



    // Left and Right Supports

    glColor3ub(128, 87, 54);

    glBegin(GL_QUADS);

        glVertex2f(0.24f, 0.22f);

        glVertex2f(0.26f, 0.22f);

        glVertex2f(0.26f, 0.18f);

        glVertex2f(0.24f, 0.18f);



        glVertex2f(0.30f, 0.22f);

        glVertex2f(0.32f, 0.22f);

        glVertex2f(0.32f, 0.18f);

        glVertex2f(0.30f, 0.18f);

    glEnd();



    // Cabin Body

    glColor3ub(230, 179, 77);

    glBegin(GL_POLYGON);

        glVertex2f(0.32f, 0.18f);

        glVertex2f(0.32f, 0.14f);

        glVertex2f(0.30f, 0.12f);

        glVertex2f(0.26f, 0.12f);

        glVertex2f(0.24f, 0.14f);

        glVertex2f(0.24f, 0.18f);

    glEnd();





    // ==============================

    // Left Upper Cabin

    // ==============================



    // Roof

    glColor3ub(214, 89, 77);

    glBegin(GL_TRIANGLES);

        glVertex2f(0.28f, 0.66f);

        glVertex2f(0.34f, 0.62f);

        glVertex2f(0.22f, 0.62f);

    glEnd();



    // Left and Right Supports

    glColor3ub(128, 87, 54);

    glBegin(GL_QUADS);

        glVertex2f(0.24f, 0.62f);

        glVertex2f(0.26f, 0.62f);

        glVertex2f(0.26f, 0.58f);

        glVertex2f(0.24f, 0.58f);



        glVertex2f(0.30f, 0.62f);

        glVertex2f(0.32f, 0.62f);

        glVertex2f(0.32f, 0.58f);

        glVertex2f(0.30f, 0.58f);

    glEnd();



    // Cabin Body

    glColor3ub(230, 179, 77);

    glBegin(GL_POLYGON);

        glVertex2f(0.32f, 0.58f);

        glVertex2f(0.32f, 0.54f);

        glVertex2f(0.30f, 0.52f);

        glVertex2f(0.26f, 0.52f);

        glVertex2f(0.24f, 0.54f);

        glVertex2f(0.24f, 0.58f);

    glEnd();



    // ==============================

// ==========================================
    // VILLAGE MARKET STALL
    // ==========================================

    // Back wall
    glColor3ub(210, 164, 105);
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
    // FULL SOLID RED ROOF
    // ==========================================

    glColor3ub(190, 35, 30);
    glBegin(GL_POLYGON);
        glVertex2f(-0.96f, -0.025f);
        glVertex2f(-0.70f,  0.125f);
        glVertex2f(-0.40f, -0.025f);
        glVertex2f(-0.44f, -0.065f);
        glVertex2f(-0.92f, -0.065f);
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
        // Flag 1 - Yellow
        glColor3ub(255, 210, 35);
        glVertex2f(-0.88f, -0.075f); glVertex2f(-0.82f, -0.075f); glVertex2f(-0.85f, -0.125f);
        // Flag 2 - Green
        glColor3ub(35, 190, 85);
        glVertex2f(-0.81f, -0.075f); glVertex2f(-0.75f, -0.075f); glVertex2f(-0.78f, -0.125f);
        // Flag 3 - Blue
        glColor3ub(45, 115, 220);
        glVertex2f(-0.74f, -0.075f); glVertex2f(-0.68f, -0.075f); glVertex2f(-0.71f, -0.125f);
        // Flag 4 - Red
        glColor3ub(235, 55, 65);
        glVertex2f(-0.67f, -0.075f); glVertex2f(-0.61f, -0.075f); glVertex2f(-0.64f, -0.125f);
        // Flag 5 - Orange
        glColor3ub(255, 135, 35);
        glVertex2f(-0.60f, -0.075f); glVertex2f(-0.54f, -0.075f); glVertex2f(-0.57f, -0.125f);
        // Flag 6 - Pink
        glColor3ub(245, 105, 170);
        glVertex2f(-0.53f, -0.075f); glVertex2f(-0.47f, -0.075f); glVertex2f(-0.50f, -0.125f);
    glEnd();

    // Small stall owner: compact head and a different coloured rectangular body.
    glColor3ub(255, 210, 160);
    circleFill(-0.68f, -0.155f, 0.018f);
    glColor3ub(205, 65, 145);
    glBegin(GL_QUADS);
        glVertex2f(-0.705f, -0.177f);
        glVertex2f(-0.655f, -0.177f);
        glVertex2f(-0.655f, -0.242f);
        glVertex2f(-0.705f, -0.242f);
    glEnd();

    // ==========================================
    // STALL COUNTER
    // ==========================================

    // Counter front panel
    glColor3ub(105, 65, 39);
    glBegin(GL_QUADS);
        glVertex2f(-0.86f, -0.34f);
        glVertex2f(-0.50f, -0.34f);
        glVertex2f(-0.50f, -0.255f);
        glVertex2f(-0.86f, -0.255f);
    glEnd();

    // Counter top
    glColor3ub(185, 126, 72);
    glBegin(GL_QUADS);
        glVertex2f(-0.89f, -0.255f);
        glVertex2f(-0.47f, -0.255f);
        glVertex2f(-0.50f, -0.225f);
        glVertex2f(-0.86f, -0.225f);
    glEnd();

    // ==========================================
    // THREE POTS ON THE COUNTER
    // ==========================================

    glColor3ub(176, 91, 48);
    circleFill(-0.80f, -0.205f, 0.025f);
    circleFill(-0.68f, -0.205f, 0.025f);
    circleFill(-0.56f, -0.205f, 0.025f);

    glColor3ub(103, 58, 37);
    circleLine(-0.80f, -0.205f, 0.025f);
    circleLine(-0.68f, -0.205f, 0.025f);
    circleLine(-0.56f, -0.205f, 0.025f);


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



    glRasterPos2f(-0.29f, 0.28f);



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
    // THREE CARNIVAL VISITORS
    // Based on the proportions of the supplied Human 1 coordinates
    // ==========================================

    // Visitor 1 - blue shirt and trousers
    drawCarnivalHuman(-0.27f, -0.085f, 0.92f, 25, 75, 220, 0);

    // Visitor 2 - purple sari
    drawCarnivalHuman(0.12f, -0.085f, 0.92f, 150, 30, 190, 1);

    // Visitor 3 - yellow shirt, smaller child
    drawCarnivalHuman(0.57f, -0.265f, 0.72f, 245, 220, 20, 0);

    // ==============================
    // Green Bushes Behind the Fences
    // ==============================

    // LEFT BUSH - draw first so the fence stays in front
    glColor3ub(18, 112, 35);
    circleFill(-0.96f, -0.79f, 0.105f);
    circleFill(-0.88f, -0.73f, 0.125f);
    circleFill(-0.78f, -0.78f, 0.105f);

    glColor3ub(35, 145, 43);
    circleFill(-0.94f, -0.73f, 0.085f);
    circleFill(-0.84f, -0.69f, 0.095f);
    circleFill(-0.75f, -0.73f, 0.080f);

    // RIGHT BUSH - draw first so the fence stays in front
    glColor3ub(18, 112, 35);
    circleFill(0.70f, -0.79f, 0.105f);
    circleFill(0.81f, -0.73f, 0.125f);
    circleFill(0.92f, -0.78f, 0.105f);

    glColor3ub(35, 145, 43);
    circleFill(0.73f, -0.73f, 0.080f);
    circleFill(0.84f, -0.69f, 0.095f);
    circleFill(0.95f, -0.73f, 0.085f);


    // ==============================
    // Small Red, Yellow and White Flowers
    // Drawn on the bushes before the fences
    // ==============================

    // LEFT BUSH FLOWERS - RED
    glColor3ub(230, 35, 45);
    circleFill(-0.96f, -0.68f, 0.014f);
    circleFill(-0.84f, -0.63f, 0.014f);
    circleFill(-0.76f, -0.68f, 0.014f);

    // LEFT BUSH FLOWERS - YELLOW
    glColor3ub(255, 220, 35);
    circleFill(-0.91f, -0.64f, 0.014f);
    circleFill(-0.80f, -0.69f, 0.014f);

    // LEFT BUSH FLOWERS - WHITE
    glColor3ub(255, 255, 255);
    circleFill(-0.99f, -0.72f, 0.012f);
    circleFill(-0.87f, -0.68f, 0.012f);
    circleFill(-0.73f, -0.71f, 0.012f);

    // RIGHT BUSH FLOWERS - RED
    glColor3ub(230, 35, 45);
    circleFill(0.72f, -0.68f, 0.014f);
    circleFill(0.85f, -0.63f, 0.014f);
    circleFill(0.94f, -0.68f, 0.014f);

    // RIGHT BUSH FLOWERS - YELLOW
    glColor3ub(255, 220, 35);
    circleFill(0.77f, -0.64f, 0.014f);
    circleFill(0.90f, -0.69f, 0.014f);

    // RIGHT BUSH FLOWERS - WHITE
    glColor3ub(255, 255, 255);
    circleFill(0.69f, -0.72f, 0.012f);
    circleFill(0.82f, -0.68f, 0.012f);
    circleFill(0.97f, -0.71f, 0.012f);


    // ==============================
    // Bottom Left and Bottom Right Fences
    // 3 vertical sticks and 3 horizontal sticks
    // ==============================

    glColor3ub(128, 70, 35);

    // BOTTOM LEFT FENCE - VERTICAL STICKS
    glBegin(GL_QUADS);
        // Vertical stick 1
        glVertex2f(-0.98f, -0.98f);
        glVertex2f(-0.945f, -0.98f);
        glVertex2f(-0.945f, -0.72f);
        glVertex2f(-0.98f, -0.72f);

        // Vertical stick 2
        glVertex2f(-0.85f, -0.98f);
        glVertex2f(-0.815f, -0.98f);
        glVertex2f(-0.815f, -0.72f);
        glVertex2f(-0.85f, -0.72f);

        // Vertical stick 3
        glVertex2f(-0.72f, -0.98f);
        glVertex2f(-0.685f, -0.98f);
        glVertex2f(-0.685f, -0.72f);
        glVertex2f(-0.72f, -0.72f);

        // Horizontal stick 1 - top
        glVertex2f(-1.00f, -0.77f);
        glVertex2f(-0.67f, -0.77f);
        glVertex2f(-0.67f, -0.735f);
        glVertex2f(-1.00f, -0.735f);

        // Horizontal stick 2 - middle
        glVertex2f(-1.00f, -0.87f);
        glVertex2f(-0.67f, -0.87f);
        glVertex2f(-0.67f, -0.835f);
        glVertex2f(-1.00f, -0.835f);

        // Horizontal stick 3 - bottom
        glVertex2f(-1.00f, -0.97f);
        glVertex2f(-0.67f, -0.97f);
        glVertex2f(-0.67f, -0.935f);
        glVertex2f(-1.00f, -0.935f);
    glEnd();

    // BOTTOM RIGHT FENCE - VERTICAL STICKS
    glBegin(GL_QUADS);
        // Vertical stick 1
        glVertex2f(0.67f, -0.98f);
        glVertex2f(0.705f, -0.98f);
        glVertex2f(0.705f, -0.72f);
        glVertex2f(0.67f, -0.72f);

        // Vertical stick 2
        glVertex2f(0.815f, -0.98f);
        glVertex2f(0.85f, -0.98f);
        glVertex2f(0.85f, -0.72f);
        glVertex2f(0.815f, -0.72f);

        // Vertical stick 3
        glVertex2f(0.945f, -0.98f);
        glVertex2f(0.98f, -0.98f);
        glVertex2f(0.98f, -0.72f);
        glVertex2f(0.945f, -0.72f);

        // Horizontal stick 1 - top
        glVertex2f(0.66f, -0.77f);
        glVertex2f(1.00f, -0.77f);
        glVertex2f(1.00f, -0.735f);
        glVertex2f(0.66f, -0.735f);

        // Horizontal stick 2 - middle
        glVertex2f(0.66f, -0.87f);
        glVertex2f(1.00f, -0.87f);
        glVertex2f(1.00f, -0.835f);
        glVertex2f(0.66f, -0.835f);

        // Horizontal stick 3 - bottom
        glVertex2f(0.66f, -0.97f);
        glVertex2f(1.00f, -0.97f);
        glVertex2f(1.00f, -0.935f);
        glVertex2f(0.66f, -0.935f);
    glEnd();

   glFlush();

}







int main(int argc, char** argv) {

   glutInit(&argc, argv);

   glutInitWindowSize(1200, 600);

   glutInitWindowPosition(50, 50);

   glutCreateWindow("Computer Graphics Project - Village Carnival");

   glutDisplayFunc(display);

   glutMainLoop();

   return 0;

}


