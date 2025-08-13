#include <GL/glut.h>
#include <iostream>

void renderScene(void) {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glBegin(GL_LINES);            // Ось Y
	glVertex3f(0.0, -1.0, 0.0);
	glVertex3f(0.0, 1.0, 0.0);
	glVertex3f(-0.05, 0.95, 0.0);
	glVertex3f(0.0, 1.0, 0.0);
	glVertex3f(0.05, 0.95, 0.0);
	glVertex3f(0.0, 1.0, 0.0);
	glEnd();

	glBegin(GL_LINES);            // Ось X
	glVertex3f(-1.0, 0.0, 0.0);
	glVertex3f(1.0, 0.0, 0.0);
	glVertex3f(0.95, 0.05, 0.0);
	glVertex3f(1.0, 0.0, 0.0);
	glVertex3f(0.95, -0.05, 0.0);
	glVertex3f(1.0, 0.0, 0.0);
	glEnd();

	glBegin(GL_LINE_STRIP);
	double x, y;
	for (size_t i = 0; i <= 40; i++)
	{
		x = -1 + 0.05 * i;
		y = exp(-2 * x) * sin(2 * x);
		glVertex3f(x, y, 0.0);
	}
	glEnd();

	glutSwapBuffers();
}

int main(int argc, char** argv) {

	// инициализация
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(600, 600);
	glutCreateWindow("1 lab");

	// регистрация обратных вызовов
	glutDisplayFunc(renderScene);

	// Основной цикл GLUT
	glutMainLoop();

	return 1;
}