#include <gl\glut.h>
#include <cmath>
#include <iostream>
#include <D:\Projects\Komp_gr\logo\glaux.h>
#pragma comment(lib, "GLAUX.lib")
#pragma comment(lib, "legacy_stdio_definitions.lib")

float H{ 1.5000000000000000000 };
constexpr double M_PI{ 3.14159265358979323846 };
bool key_F_{ false };
GLfloat angle{ 0 };
GLuint figure_list{ 1 }, space_list{ 2 };
GLfloat light{ 0 };

void draw_light() {
	glPushMatrix();
	glRotatef(angle, 0, 1, 0);

	GLfloat myLightPosition[] = { -1.27914, -5.3418, 14.6206, 1.0 };

	glLightfv(GL_LIGHT0, GL_POSITION, myLightPosition);
	//glLightfv(GL_LIGHT1, GL_AMBIENT, LightAmbient);
	glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.0000000000001);
	//GLfloat diffuse[] = { 1, 1, 1, 1 };
	//glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
	glEnable(GL_LIGHT0);
	glPopMatrix();
}

void display() {
	glPushMatrix();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);

	double  eye_x1 = -2.11462;
	double eye_y1 = 16.9869;
	double eye_z1 = 5.80986;

	gluLookAt(eye_x1, eye_y1, eye_z1, 0.0, 0.0, 0.0, 0.0, 0.1, 0.0);
	glEnable(GL_LIGHTING);
	draw_light();
	glCallList(figure_list);
	glDisable(GL_LIGHTING);

	glDisable(GL_DEPTH_TEST);
	glPopMatrix();
	glFlush();
	glutSwapBuffers();
}

void idle() {
	glutPostRedisplay();
}

void init() {
	glClearColor(0.0, 0.0, 0.0, 0.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(30, 1080.0 / 720, 1, 50);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	figure_list = 1;
	glNewList(figure_list, GL_COMPILE);

	GLfloat ambient[] = { 0.19225, 0.19225, 0.19225, 1 };
	GLfloat diffuse[] = { 0.50754, 0.50754, 0.50754, 1 };
	GLfloat specular[] = { 0.0001, 0.0001, 0.0001, 1 };
	GLfloat shininess[] = { 51.2 }; //51.2

	glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, shininess);

	GLdouble t{ 0 };
	//круг низ

	int countOfs{ 320 };
	double rad_i{ 1.5 };
	double rad_o{ 1.9 };
	int point_X{ 1 };
	int point_Y{ 0 };
	while (t < 360) {
		glBegin(GL_POLYGON);
		glNormal3f(0, -1, 0);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	//круг верх
	while (t < 360)
	{
		glBegin(GL_POLYGON);

		double p(0.1);
		double rad_o2{ rad_o - (rad_o - rad_i) / 2 };
		glNormal3f(-rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, p, -rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);
		glVertex3f(rad_o2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_o2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f((rad_i * sin(M_PI * (1 * t) / 180.0) + point_X), H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_o2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);

		double p(0.1);
		double rad_i2{ rad_i + (rad_o - rad_i) / 2 };
		glNormal3f(rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, p, +rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);

		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_i2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f((rad_i2 * sin(M_PI * (1 * t) / 180.0) + point_X), H + p, rad_i2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	//круг внутрь
	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);
		glNormal3f(-rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, 0, -rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	//круг наруж
	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);
		glNormal3f(rad_o * sin(M_PI * (1 * t + 16) / 180.0) + point_X, 0, rad_o * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);

		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	//круг низ

	countOfs = 320;
	point_X = -1;
	point_Y = 0;
	while (t < 360) {
		glBegin(GL_POLYGON);
		glNormal3f(0, -1, 0);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);

		double p(0.1);
		double rad_o2{ rad_o - (rad_o - rad_i) / 2 };
		glNormal3f(-rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, p, -rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);
		glVertex3f(rad_o2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_o2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f((rad_i * sin(M_PI * (1 * t) / 180.0) + point_X), H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_o2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);

		double p(0.1);
		double rad_i2{ rad_i + (rad_o - rad_i) / 2 };
		glNormal3f(rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, p, +rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);

		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_i2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f((rad_i2 * sin(M_PI * (1 * t) / 180.0) + point_X), H + p, rad_i2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	//круг внутрь
	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);
		glNormal3f(-rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, 0, -rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	//круг наруж
	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);
		glNormal3f(rad_o * sin(M_PI * (1 * t + 16) / 180.0) + point_X, 0, rad_o * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);

		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	//круг низ

	countOfs = 320;
	point_X = -3;
	point_Y = 0;
	while (t < 360) {
		glBegin(GL_POLYGON);
		glNormal3f(0, -1, 0);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);

		double p(0.1);
		double rad_o2{ rad_o - (rad_o - rad_i) / 2 };
		glNormal3f(-rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, p, -rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);
		glVertex3f(rad_o2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_o2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f((rad_i * sin(M_PI * (1 * t) / 180.0) + point_X), H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_o2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);

		double p(0.1);
		double rad_i2{ rad_i + (rad_o - rad_i) / 2 };
		glNormal3f(rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, p, +rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);

		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_i2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f((rad_i2 * sin(M_PI * (1 * t) / 180.0) + point_X), H + p, rad_i2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	//круг внутрь
	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);
		glNormal3f(-rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, 0, -rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	//круг наруж
	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);
		glNormal3f(rad_o * sin(M_PI * (1 * t + 16) / 180.0) + point_X, 0, rad_o * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);

		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	//круг низ

	countOfs = 320;
	point_X = 3;
	point_Y = 0;
	while (t < 360) {
		glBegin(GL_POLYGON);
		glNormal3f(0, -1, 0);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	//круг верх
	while (t < 360)
	{
		glBegin(GL_POLYGON);

		double p(0.1);
		double rad_o2{ rad_o - (rad_o - rad_i) / 2 };
		glNormal3f(-rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, p, -rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);
		glVertex3f(rad_o2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_o2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f((rad_i * sin(M_PI * (1 * t) / 180.0) + point_X), H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_o2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);

		double p(0.1);
		double rad_i2{ rad_i + (rad_o - rad_i) / 2 };
		glNormal3f(rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, p, +rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);

		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i2 * sin(M_PI * (1 * t) / 180.0) + point_X, H + p, rad_i2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f((rad_i2 * sin(M_PI * (1 * t) / 180.0) + point_X), H + p, rad_i2 * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	//круг внутрь
	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);
		glNormal3f(-rad_i * sin(M_PI * (1 * t + 16) / 180.0) + point_X, 0, -rad_i * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_i * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_i * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}

	//круг наруж
	t = 0;
	while (t < 360)
	{
		glBegin(GL_POLYGON);
		glNormal3f(rad_o * sin(M_PI * (1 * t + 16) / 180.0) + point_X, 0, rad_o * cos(M_PI * (1 * t + 16) / 180.0) + point_Y);

		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		t += 360.0f / countOfs;
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, H, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glVertex3f(rad_o * sin(M_PI * (1 * t) / 180.0) + point_X, 1, rad_o * cos(M_PI * (1 * t) / 180.0) + point_Y);
		glEnd();
	}
	glEndList();
}

void keyboardKeys(unsigned char key, int x, int y) {
	//space_keys(key, x, y);
}

void main(int argc, char* argv[]) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GL_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(1080, 720);
	glutInitWindowPosition(0, 0);
	glutCreateWindow("name");
	glutDisplayFunc(display);
	glutIdleFunc(idle);
	glutKeyboardFunc(keyboardKeys);
	init();
	glutMainLoop();
}