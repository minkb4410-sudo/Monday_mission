#include <iostream>
#include <vector>

#include "Constants.h"

#include "Light.h"
#include "Sphere.h"
#include "Map.h"

#include <GL/freeglut.h>
#include <string>

using namespace std;

const int FPS = 60;
int sTime = 0;
int eTime = 0;

Light light(BOUNDARY_X, BOUNDARY_Y, BOUNDARY_X / 2, GL_LIGHT0);

Sphere bomberman(BLOCK_SIZE / 2.0f, 20, 20);
Map map;


void displayCharacters(void* font, const std::string& str, float x, float y) {
	glRasterPos2f(x, y);

	for (char c : str) {
		glutBitmapCharacter(font, c);
	}
}


void initialize() {
	// Light
	light.setAmbient(0.5f, 0.5f, 0.5f, 1.0f);
	light.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
	light.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);

	// BomberMan
	Material mtl;
	mtl.setEmission(0.2f, 0.2f, 0.2f, 1.0f);
	mtl.setAmbient(0.6f, 0.6f, 0.0f, 1.0f);
	mtl.setDiffuse(0.8f, 0.8f, 0.0f, 1.0f);
	mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
	mtl.setShininess(30.0f);

	bomberman.setIndexPosition(NUM_COL / 2, NUM_ROW / 2);
	bomberman.setVelocity(Vector3f(0.0f, 0.0f, 0.0f));
	bomberman.setMTL(mtl);

	// Map
	map.createMap();
}

void idle() {
	float frameDuration = 1000.0f / FPS;
	eTime = glutGet(GLUT_ELAPSED_TIME);

	if (eTime - sTime > frameDuration) {
		/* Implement: update direction and move Bomber-Man */
		if (bomberman.getCurrentDirection() == Sphere::DIRECTION::NONE)
			bomberman.updateDirection();

		if (bomberman.isIndexPositionUpdated()) {
			bomberman.updateDirection();
		}

		switch (bomberman.getCurrentDirection()) {
		case Sphere::LEFT:
			bomberman.setVelocity(-MOVE_SPEED, 0.0f, 0.0f);
			break;
		case Sphere::RIGHT:
			bomberman.setVelocity(MOVE_SPEED, 0.0f, 0.0f);
			break;
		case Sphere::UP:
			bomberman.setVelocity(0.0f, MOVE_SPEED, 0.0f);
			break;
		case Sphere::DOWN:
			bomberman.setVelocity(0.0f, -MOVE_SPEED, 0.0f);
			break;
		default:
			bomberman.setVelocity(0.0f, 0.0f, 0.0f);
			break;
		}


		bomberman.move();

		sTime = eTime;
		glutPostRedisplay();
	}
}

void display() {
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-BOUNDARY_X, BOUNDARY_X, -BOUNDARY_Y, BOUNDARY_Y, -100.0, 100.0);
	//gluOrtho2D(-BOUNDARY_X, BOUNDARY_X, -BOUNDARY_Y, BOUNDARY_Y);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	// Draw 2D
	/* Implement: (1) draw map, and (2) draw student ID and name */
	map.draw();
	
	glColor3f(1.0f, 1.0f, 1.0f);

	displayCharacters(
		GLUT_BITMAP_HELVETICA_18,
		"2024-13326 Min Gyeongbin",
		-BOUNDARY_X + 20.0f,
		BOUNDARY_Y - 30.0f
	);

	

	// Draw 3D
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(light.getID());
	light.draw();

	bomberman.draw();

	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glDisable(light.getID());

	glutSwapBuffers();
}

void keyboardDown(unsigned char key, int x, int y) {
	switch (key)
	{
	case 27:
		exit(0);
	default:
		break;
	}

	glutPostRedisplay();
}

void specialKeyDown(int key, int x, int y) {
	/* Implement: set next directions */
	switch (key) {
	case GLUT_KEY_LEFT:
		bomberman.setNextDirection(Sphere::LEFT);
		break;

	case GLUT_KEY_RIGHT:
		bomberman.setNextDirection(Sphere::RIGHT);
		break;

	case GLUT_KEY_UP:
		bomberman.setNextDirection(Sphere::UP);
		break;

	case GLUT_KEY_DOWN:
		bomberman.setNextDirection(Sphere::DOWN);
		break;
	}
}

int main(int argc, char** argv) {
	// init GLUT and create Window
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowPosition(WINDOW_X, WINDOW_Y);
	glutInitWindowSize(WINDOW_W, WINDOW_H);
	glutCreateWindow("Move bomber man");

	initialize();

	// register callbacks
	glutDisplayFunc(display);
	glutIdleFunc(idle);
	glutKeyboardFunc(keyboardDown);
	glutSpecialFunc(specialKeyDown);

	// enter GLUT event processing cycle
	glutMainLoop();

	return 0;
}
