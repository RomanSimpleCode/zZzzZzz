#include <GL/glut.h>
#include <stdlib.h> x0 y0 Рис. 1. Заданная сцена
#include <math.h>
#include <windows.h>
#define PI 3.1459
GLfloat R = 600.0 / 600; //Форматное соотношение
GLfloat w = 40; //Ширина мирового окна
GLfloat h; //Высота мирового окна
GLfloat l, r, b, t; //Параметры мирового окна
GLfloat jj{ 1.3 };
bool povtor{ 0 };

void init(void)
{
	h = w / R; l = -w / 2; r = w / 2; b = -h / 2; t = h / 2; //Расчет параметров миро-вого окна
	glClearColor(0.0, 0.0, 0.0, 0.0);
	glClear(GL_COLOR_BUFFER_BIT);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(l, r, b, t);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

// Тут был reshape

void fig0(void)
{
	glColor3f(0.0, 1.0, 0.0);
	int x{ 5 };
	glBegin(GL_POLYGON);
	
	for (float i = 0.0; i < 360; i++)
	{
		glVertex2f(x * cos(i) - 10, x * sin(i));
	}
	glEnd();
}

void scene(void)
{
	glClear(GL_COLOR_BUFFER_BIT);

	glPushMatrix();

	if (povtor) {
		glTranslatef(20.0 - jj * 4, 0.0 + jj * 2, 0.0);
		glScalef(jj, jj, 0.0);
	}
	else {
		glTranslatef(20.0, 0.0, 0.0);
		glScalef(1.0, 1.0, 0.0);
	}
	fig0();

	glPopMatrix();


	glPushMatrix();
	if (povtor) {
		glTranslatef(0.0, 0.0, 0.0);
		glScalef(1.0, 1.0, 0.0);
	}
	else {
		glTranslatef(0.0 + jj * 4, 0.0 + jj * 2, 0.0);
		glScalef(jj, jj, 0.0);
	}
	fig0();

	glPopMatrix();

	glFlush();
	glutSwapBuffers();

	if (povtor) povtor = 0;
	else povtor = 1;

	Sleep(500);
}

void main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
	glutInitWindowSize(600, 600);
	glutInitWindowPosition(20, 20);
	glutCreateWindow("Myprog");
	// glutReshapeFunc(reshape);
	glutDisplayFunc(scene);
	glutIdleFunc(scene);
	init();
	glutMainLoop();
}