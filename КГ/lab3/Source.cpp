#include <gl\glut.h>
#include <windows.h>
#include <math.h>
#include <iostream>

GLfloat angle = 0;
bool storona{ 0 };
float red = 1.0f, blue = 1.0f, green = 1.0f;

GLfloat width = 0.25;
GLfloat height = 0.5;

void init(void)
{
	glClearColor(1.0, 1.0, 0.0, 0.0);

	glMatrixMode(GL_PROJECTION);

	glLoadIdentity();

	gluPerspective(60, 1, 1, 10);

	glMatrixMode(GL_MODELVIEW);

	glLoadIdentity();
}

void myDisplay()
{
	glPushMatrix(); //Сохраняем VM = 1

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glEnable(GL_DEPTH_TEST);

	gluLookAt(3, 2, 1, 0, 0, 0, 0, 1, 0); // VM=Fwe

	GLfloat myLightPosition[] = { 3.0, 3.0, 3.0, 1.0 }; // Источник света в CKw

	glLightfv(GL_LIGHT0, GL_POSITION, myLightPosition); /*Позиция ис-точника света будет преобразована в CKe*/

	glEnable(GL_LIGHTING);

	glEnable(GL_LIGHT0);

	glPushMatrix(); //Сохраняем VM=Fwe

	// glRotatef(angle, 0, 1, 0); // VM=Fwe*R
	glRotatef(angle, 0, 1, 0); // VM=Fwe*R*R
	std::cout << angle << std::endl;
	glutSolidTorus(width, height, 20, 20);

	glPopMatrix(); // Восстанавливаем VM=Fwe

	glDisable(GL_LIGHTING); //Выключаем освещение

	glBegin(GL_LINES);

	glColor3f(1, 0, 0); glVertex3f(0, 0, 0); glVertex3f(1, 0, 0);

	glColor3f(0, 1, 0); glVertex3f(0, 0, 0); glVertex3f(0, 1, 0);

	glColor3f(0, 0, 1); glVertex3f(0, 0, 0); glVertex3f(0, 0, 1);

	glEnd();

	glBegin(GL_LINES);

	glColor3f(1, 1, 1); glVertex3f(3, 3, 3); glVertex3f(0.0, 0.0, 0.0);

	glEnd();

	glPopMatrix();

	glutSwapBuffers();

	Sleep(5);
}

void myReshape(int width, int height)
{
	if (width / height < 1) glViewport(0, 0, width, width);
	else glViewport(0, 0, height, height);
}

void myIdle()
{
	if (!storona) {
		angle += 0.5;
		if (angle > 360.0) angle = 0;
	}
	else {
		angle -= 0.5;
		if (angle < 0) angle = 360;
	}

	glutPostRedisplay();
}

void processNormalKeys(unsigned char key, int x, int y) {
	int mod;
	switch (key) {
	case 120:
		storona = 0;
		std::cout << "Pressed" << std::endl;

		break;
	case 121:
		storona = 1;
		std::cout << "Pressed" << std::endl;

		break;
	}
}

void mouseButton(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON) {
		if (width, height < 1 ) {
			width += 0.5;
			height += 0.5;
		}
		std::cout << "pressed" << std::endl;
	}
	if (button == GLUT_RIGHT_BUTTON) {
		if (width, height > 0.5) {
			width -= 0.5;
			height -= 0.5;
		}
		std::cout << "pressed" << std::endl;
	}
}


int main(int argc, char* argv[])
{
	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);

	glutInitWindowSize(800, 800);

	glutInitWindowPosition(0, 0);

	glutCreateWindow("my window");

	glutDisplayFunc(myDisplay);

	glutReshapeFunc(myReshape);

	glutIdleFunc(myIdle);

	glutKeyboardFunc(processNormalKeys);
	glutMouseFunc(mouseButton);

	init();

	glutMainLoop();
}