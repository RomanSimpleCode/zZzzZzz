#include <gl\glut.h>
#include <iostream>

GLfloat X = 0, Y = 0, R, choiceVar;

void init();
void draw();

void myReshape(int width, int height)
{
	if (height != 0) {
		if (width / height < 1) glViewport(10, 10, width - 50, width - 50);
		else glViewport(10, 10, height - 50, height - 50);
	}
}

//Главная функция
int main(int argc, char** argv)
{
	setlocale(LC_ALL, "");
	std::cout << "Введите радиус:\n";
	std::cin >> R;
	std::cout << "\nКаким способом построить график?\n";
	std::cout << "1. алгоритм Брезенхема\n";
	std::cout << "2. метод ЦДА\n";
	std::cin >> choiceVar;
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(640, 640);
	glutInitWindowPosition(0, 0);
	glutCreateWindow("Lab 6");
	init();
	glutDisplayFunc(draw);
	glutReshapeFunc(myReshape);
	glutMainLoop();
}

//Функция инициализации
void init()
{
	glClearColor(1.0, 1.0, 1.0, 0.0);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-100.0, 100.0, -100.0, 100.0);
}

//Функциярисования
void draw()
{
	GLfloat A = 100, X = 0, Y = 0;
	glClear(GL_COLOR_BUFFER_BIT);
	glColor3f(0.0, 0.0, 0.0);
	glBegin(GL_LINES);
	glVertex2f(-A, 0.0); glVertex2f(A, 0.0);
	glVertex2f(0.0, 100.0); glVertex2f(0.0, -100.0);
	glEnd();

	if (choiceVar == 1) {
		// Дуга окружности в заданной четверти в указанном направлении (1)
		GLfloat Xn = R, Yn = 0, Xk = 0, Yk = -R;
		glColor3f(1.0, 0.0, 0.0);
		glBegin(GL_LINE_STRIP);
		X = Xn;
		Y = Yn;

		glVertex2f(X, Y);
		while (Y > Yk || X > Xk) {
			if ((pow(Y, 2) + pow(X, 2) - pow(R, 2)) > 0) {
				X = X - 1;
				glVertex2f(X, Y);
			}
			else if ((pow(Y, 2) + pow(X, 2) - pow(R, 2)) < 0) {
				Y = Y - 1;
				glVertex2f(X, Y);
			}
			else {
				if (Y <= X) Y = Y - 1;
				else X = X - 1;
				glVertex2f(X, Y);
			}
			std::cout << X << " ";
			std::cout << Y << std::endl;
		}
		glEnd();
	}
	else {
		// Дуга окружности в заданной четверти в указанном направлении (1)
		glVertex2f(X, Y);
		glColor3f(1.0, 0.0, 1.0);
		GLfloat X2 = R, Y2 = 0; // начальные координаты
		GLfloat dX, dY;
		X = 0; Y = -R; // конечные координаты
		glBegin(GL_LINE_STRIP);
		glVertex2f(X2, Y2);
		while (X <= X2 || Y <= Y2) {
			dX = X2 / R;
			dY = Y2 / R;
			Y2 = Y2 - dX;
			X2 = X2 + dY;
			glVertex2f(X2, Y2);

		}
		glEnd();

	}
	glFlush();
}