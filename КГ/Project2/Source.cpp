#include <stdlib.h>
#include <GL\glut.h>

// инициализация переменных цвета в 1.0
// треугольник - белый
float red = 1.0f, blue = 1.0f, green = 1.0f;

// угол поворота
float angle = 0.0f;

void changeSize(int w, int h) {
	// предотвращение деления на ноль
	if (h == 0)
		h = 1;
	float ratio = w * 1.0 / h;
	// используем матрицу проекции
	glMatrixMode(GL_PROJECTION);
	// обнуляем матрицу
	glLoadIdentity();
	// установить параметры вьюпорта
	glViewport(0, 0, w, h);
	// установить корректную перспективу
	gluPerspective(45.0f, ratio, 0.1f, 100.0f);
	// вернуться к матрице проекции
	glMatrixMode(GL_MODELVIEW);
}

void renderScene(void) {

	// очистить буфер цвета и глубины.
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	// обнулить трансформацию
	glLoadIdentity();

	GLfloat myLightPosition[] = { 3.0, 3.0, 3.0, 1.0 }; // Источник света в CKw
	glLightfv(GL_LIGHT0, GL_POSITION, myLightPosition); /*Позиция ис-точника света будет преобразована в CKe*/
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);

	// установить камеру
	gluLookAt(0.0f, 0.0f, 10.0f,
		0.0f, 0.0f, 0.0f,
		0.75f, 1.0f, 1.0f);
	//поворот на заданную величину
	glRotatef(angle, 0.0f, 1.0f, 0.0f);
	// установить цвет модели
	glColor3f(red, green, blue);
	
	glutSolidTorus(0.25, 0.5, 20, 20);

	angle += 0.1f;

	glDisable(GL_LIGHTING); //Выключаем освещение

	glutSwapBuffers();
}

void processNormalKeys(unsigned char key, int x, int y) {
	int mod;
	switch (key) {
	case GLUT_KEY_F1:
		mod = glutGetModifiers();
		if (mod == (GLUT_ACTIVE_CTRL | GLUT_ACTIVE_ALT)) {
			red = 1.0; green = 0.0; blue = 0.0;
		}
		break;
	case 120:
		red = 0.0;
		green = 1.0;
		blue = 0.0; break;
	case 121:
		red = 0.0;
		green = 0.0;
		blue = 1.0; break;
	}
}

void processSpecialKeys(int key, int x, int y) {

	switch (key) {
	case GLUT_KEY_F1:
		red = 1.0;
		green = 0.0;
		blue = 0.0; break;
	case GLUT_KEY_F2:
		red = 0.0;
		green = 1.0;
		blue = 0.0; break;
	case GLUT_KEY_F3:
		red = 0.0;
		green = 0.0;
		blue = 1.0; break;
	}
}

int main(int argc, char** argv) {

	// инициализация
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(400, 400);
	glutCreateWindow("Урок 4");

	// регистрация
	glutDisplayFunc(renderScene);
	glutReshapeFunc(changeSize);
	glutIdleFunc(renderScene);

	// наши новые функции
	glutKeyboardFunc(processNormalKeys);
	// glutSpecialFunc(processSpecialKeys);

	// основной цикл
	glutMainLoop();

	return 1;
}