#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <stdio.h>
#define TAMANHO_JANELA 500

// Pontos do triangulo
float pRx = 0.1;
float pRy = 0.1;
float pGx = 0.9;
float pGy = 0.1;
float pBx = 0.5;
float pBy = 0.9;

// Controle dos arrastes
int draggingPointR = 0, draggingPointG = 0, draggingPointB = 0, choosingColor = 0;

// Cor
float gR = 0., gG = 0., gB = 0.;

// Ponto do clique da cor
float pCliqueX = 0, pCliqueY = 0;
// Pronto do clique projetado
float pProjX = 0, pProjY = 0;

void constrain();

void display(void)
{
    // Define a cor do fundo
    glClearColor(gR, gG, gB, 0.0);

    /* Limpar todos os pixels  */
    glClear(GL_COLOR_BUFFER_BIT);

    /* Define cor dos vértices com os valores R, G e B variando de 0.0 a 1.0 */
    /* Desenhar um polígono branco (retângulo) */
    glBegin(GL_POLYGON);
    glColor3f(1.0, 0.0, 0.0);
    glVertex3f(pRx, pRy, 0.0);
    glColor3f(0.0, 1.0, 0.0);
    glVertex3f(pGx, pGy, 0.0);
    glColor3f(0.0, 0.0, 1.0);
    glVertex3f(pBx, pBy, 0.0);
    glEnd();

    /* Desenha o ponto projetado. */
    glPointSize(5.0);
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_POINTS);
    glVertex3f(pProjX, pProjY, 0.0);
    glEnd();

    /* Desenha o ponto de clique. */
    glPointSize(5.0);
    glColor3f(1.0, 1.0, 0.0);
    glBegin(GL_POINTS);
    glVertex3f(pCliqueX, pCliqueY, 0.0);
    glEnd();

    /* Desenhar no frame buffer! */
    glutSwapBuffers(); // Funcao apropriada para janela double buffer
}

void init(void)
{
    /* selecionar cor de fundo (preto) */
    glClearColor(0.0, 0.0, 0.0, 0.0);

    /* inicializar sistema de visualizacao */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);
}

void motion(int x, int y)
{
    // Corrige a posicao do mouse para a posicao da janela de visualizacao
    y = TAMANHO_JANELA - y;
    GLfloat fX = (GLfloat)x / TAMANHO_JANELA;
    GLfloat fY = (GLfloat)y / TAMANHO_JANELA;

    if (choosingColor)
    {
        pCliqueX = fX;
        pCliqueY = fY;
    }
    else if (draggingPointR)
    {
        pRx = (GLfloat)x / TAMANHO_JANELA;
        pRy = (GLfloat)y / TAMANHO_JANELA;
    }
    else if (draggingPointG)
    {
        pGx = (GLfloat)x / TAMANHO_JANELA;
        pGy = (GLfloat)y / TAMANHO_JANELA;
    }
    else if (draggingPointB)
    {
        pBx = (GLfloat)x / TAMANHO_JANELA;
        pBy = (GLfloat)y / TAMANHO_JANELA;
    }

    float x1 = pBx;
    float y1 = pBy;
    float x2 = pCliqueX;
    float y2 = pCliqueY;

    float x3 = pRx;
    float y3 = pRy;
    float x4 = pGx;
    float y4 = pGy;

    float denom = (x2 - x1) * (y4 - y3) - (y2 - y1) * (x4 - x3);
    if (denom != 0.0)
    {
        float t = ((y2 - y1) * (x3 - x1) - (x2 - x1) * (y3 - y1)) / denom;
        t = t < 0.0 ? 0.0 : (t > 1.0 ? 1.0 : t);
        pProjX = x3 + t * (x4 - x3);
        pProjY = y3 + t * (y4 - y3);
    }

    float RPmag2 = (pProjX - pRx) * (pProjX - pRx) + (pProjY - pRy) * (pProjY - pRy);
    float RGmag2 = (pGx - pRx) * (pGx - pRx) + (pGy - pRy) * (pGy - pRy);
    float BCmag2 = (pCliqueX - pBx) * (pCliqueX - pBx) + (pCliqueY - pBy) * (pCliqueY - pBy);
    float BPmag2 = (pProjX - pBx) * (pProjX - pBx) + (pProjY - pBy) * (pProjY - pBy);
    float GPmag2 = (pProjX - pGx) * (pProjX - pGx) + (pProjY - pGy) * (pProjY - pGy);

    gB = 1.0 - BCmag2 / BPmag2;
    gR = (1.0 - RPmag2 / RGmag2) * (BCmag2 / BPmag2);
    gG = (1.0 - GPmag2 / RGmag2) * (BCmag2 / BPmag2);

    printf("gR %f, gG %f, gB %f\n", gR, gG, gB);

    constrain();
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y)
{
    // Corrige a posicao do mouse para a posicao da janela de visualizacao
    GLfloat fX = (GLfloat)x / TAMANHO_JANELA;
    GLfloat fY = (GLfloat)(TAMANHO_JANELA - y) / TAMANHO_JANELA;

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        choosingColor = 1;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
    {
        if ((pRx - fX) * (pRx - fX) +
                (pRy - fY) * (pRy - fY) <
            (30.0 / TAMANHO_JANELA) * (30.0 / TAMANHO_JANELA))
        {
            draggingPointR = 1;
        }
        else if ((pGx - fX) * (pGx - fX) +
                     (pGy - fY) * (pGy - fY) <
                 (30.0 / TAMANHO_JANELA) * (30.0 / TAMANHO_JANELA))
        {
            draggingPointG = 1;
        }
        else if ((pBx - fX) * (pBx - fX) +
                     (pBy - fY) * (pBy - fY) <
                 (30.0 / TAMANHO_JANELA) * (30.0 / TAMANHO_JANELA))
        {
            draggingPointB = 1;
        }
    }
    else if (button == GLUT_LEFT_BUTTON && state == GLUT_UP)
    {
        choosingColor = 0;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_UP)
    {
        draggingPointR = draggingPointG = draggingPointB = 0;
    }

    motion(x, y);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(TAMANHO_JANELA, TAMANHO_JANELA);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Cores");
    init();
    glutDisplayFunc(display);
    glutMotionFunc(motion);
    glutMouseFunc(mouse);

    glutMainLoop();

    return 0;
}

void constrain()
{
    float vertices[3][2] = {
        {pRx, pRy},
        {pGx, pGy},
        {pBx, pBy},
    };

    for (int i = 0; i < 3; i++)
    {
        float xV = vertices[i][0];
        float yV = vertices[i][1];

        float xC = pCliqueX;
        float yC = pCliqueY;

        // Aresta oposta ao vértice x1, y1
        float xA = i == 0 ? pGx : pRx;
        float yA = i == 0 ? pGy : pRy;
        float xB = i == 2 ? pGx : pBx;
        float yB = i == 2 ? pGy : pBy;

        float denom = (xC - xV) * (yB - yA) - (yC - yV) * (xB - xA);
        if (denom >= -1e-8 && denom <= 1e-8)
        {
            return;
        }

        float t = ((xA - xV) * (yB - yA) - (yA - yV) * (xB - xA)) / denom;
        float projX = xV + t * (xC - xV);
        float projY = yV + t * (yC - yV);

        float Cmag2 = (pCliqueX - xV) * (pCliqueX - xV) + (pCliqueY - yV) * (pCliqueY - yV);
        float Pmag2 = (projX - xV) * (projX - xV) + (projY - yV) * (projY - yV);

        if (Cmag2 > Pmag2)
        {
            pCliqueX = projX;
            pCliqueY = projY;
        }
    }
}
