#include <GL/glut.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
GLfloat R = 600.0 / 600; //Форматное соотношение
GLfloat w = 40; //Ширина мирового окна
GLfloat h; //Высота мирового окна
GLfloat l, r, b, t; //Параметры мирового окна
int jj{ 0 };
GLfloat angle{ 135.0 };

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
	glColor3f(0.0, 1.0, 1.0);
	glBegin(GL_QUADS);

	glVertex2f(-1.0, -13.0);
	glVertex2f(5.0, -13.0);
	glVertex2f(5.0, -10.0);
	glVertex2f(-1.0, -10.0);

	glEnd();
}

void showAxis(void)
{
	glColor3f(1.0f, 1.0f, 1.0f);
	glBegin(GL_LINE_STRIP);

	glVertex2f(-13.0, 20.0);
	glVertex2f(-13.0, -13.0);
	glVertex2f(20.0, -13.0);

	glEnd();

	glBegin(GL_TRIANGLES);

	glVertex2f(-13.0, -13.0);
	glVertex2f(-1.0, -13.0);
	glVertex2f(-7.0, -1.0);

	glEnd();

	glBegin(GL_LINE_STRIP);

	glVertex2f(-3.0, 7.0);
	glVertex2f(-15.0, -17.0);

	glEnd();

	glBegin(GL_LINE_STRIP);

	glVertex2f(-11.0, 7.0);
	glVertex2f(1.0, -17.0);

	glEnd();
}

void scene(void)
{
	glClear(GL_COLOR_BUFFER_BIT);

	showAxis();

	glMatrixMode(GL_MODELVIEW);

	glPushMatrix();

	if (jj == 1) {
		glTranslatef(-24.2, -12.4, 0.0);
		glRotatef(60.0, 0.0, 0.0, 1.0);
	}
	if (jj == 2) {
		glTranslatef(-3.4, -10.2, 0.0);
		glRotatef(207.2, 0.0, 0.0, 1.0);
	}

	fig0();

	glPopMatrix();

	glFlush();
	glutSwapBuffers();

	if (jj != 2) jj++;
	else jj = 0;

	Sleep(1000);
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