#include <GL/glut.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
GLfloat R = 640.0 / 480; //Форматное соотношение
GLfloat w = 40; //Ширина мирового окна
GLfloat h; //Высота мирового окна
GLfloat l, r, b, t; //Параметры мирового окна
GLfloat jj{ 1.0 };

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
	glBegin(GL_LINE_LOOP);

	glVertex2f(0.0, 0.0);
	glVertex2f(0.0, 5.0);
	glVertex2f(5.0, 5.0);
	glVertex2f(5.0, 0.0);

	glEnd();
}

void showAxis(void)
{
	glColor3f(1.0f, 1.0f, 1.0f);
	glBegin(GL_LINES);
	
	glVertex2f(-r, 0);
	glVertex2f(r, 0);

	glEnd();

	glBegin(GL_LINES);

	glVertex2f(0, t);
	glVertex2f(0, -t);

	glEnd();
}

void scene(void)
{
	glClear(GL_COLOR_BUFFER_BIT);

	showAxis();

	glPushMatrix();
	
	glTranslatef(5.0, 4.0, 0.0);
	fig0();

	glTranslatef(-15.0 + (1.0 - jj) * 2, 0.0 + (1.0 - jj) * 2, 0.0);
	glScalef(jj, jj, 0.0);
	fig0();
	
	glPopMatrix( );

	glFlush();
	glutSwapBuffers();

	jj += 1.0;
	if (jj > 2.1) jj = 1.0;

    Sleep(200);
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