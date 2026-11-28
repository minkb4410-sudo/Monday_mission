#include "Sphere.h"
#include <GL/freeglut.h>
#include "Constants.h"


Sphere::Sphere(float r, int sl, int st) : radius(r), slice(sl), stack(st), bInxPosUpdated(false), currDirection(NONE), nextDirection(NONE) {
	idxPos[0] = 0;
	idxPos[1] = 0;
}

void Sphere::setRadius(float r) {
	radius = r;
}

float Sphere::getRadius() const {
	return radius;
}

void Sphere::setSlice(int sl) {
	slice = sl;
}

void Sphere::setStack(int st) {
	stack = st;
}

void Sphere::setIndexPosition(int x, int y) {
	idxPos[0] = x;
	idxPos[1] = y;
	bInxPosUpdated = true;
}

bool Sphere::isIndexPositionUpdated() const {
	return bInxPosUpdated;
}

void Sphere::setCurrentDirection(DIRECTION d) {
	currDirection = d;
}

void Sphere::setNextDirection(DIRECTION d) {
	nextDirection = d;
}

Sphere::DIRECTION Sphere::getCurrentDirection() const {
	return currDirection;
}

Sphere::DIRECTION Sphere::getNextDirection() const {
	  return nextDirection;
}

void Sphere::updateDirection() {
	if (nextDirection != NONE) {
		currDirection = nextDirection;
		nextDirection = NONE;
	}
}


void Sphere::move() {
    Shape3D::move();
    bInxPosUpdated = false;

    float xFromIdx = LEFT_BOUNDARY + idxPos[0] * BLOCK_SIZE;
    float yFromIdx = TOP_BOUNDARY - idxPos[1] * BLOCK_SIZE;

    // RIGHT
    if (velocity[0] > 0.0f) {
        if (center[0] - radius * 2.0f >= xFromIdx) {
            if (idxPos[0] < NUM_COL - 1)
                setIndexPosition(idxPos[0] + 1, idxPos[1]);
            else {
                setIndexPosition(0, idxPos[1]);
				center[0] = LEFT_BOUNDARY; 
            }
            bInxPosUpdated = true;
        }
    }

    // LEFT
    else if (velocity[0] < 0.0f) {
        if (center[0] + radius * 2.0f <= xFromIdx) {
            if (idxPos[0] > 0)
                setIndexPosition(idxPos[0] - 1, idxPos[1]);
            else {
                setIndexPosition(NUM_COL - 1, idxPos[1]);
                center[0] = RIGHT_BOUNDARY;     
            }

            bInxPosUpdated = true;
        }
    }

    // UP
    else if (velocity[1] > 0.0f) {
        if (center[1] - radius * 2.0f >= yFromIdx) {
            if (idxPos[1] > 0)
                setIndexPosition(idxPos[0], idxPos[1] - 1);
            else{
                setIndexPosition(idxPos[0], NUM_ROW - 1);
                center[1] = BOTTOM_BOUNDARY;
            }

            bInxPosUpdated = true;
        }
    }
          
    // DOWN
    else if (velocity[1] < 0.0f) {
        if (center[1] + radius * 2.0f <= yFromIdx) {
            if (idxPos[1] < NUM_ROW - 1)
                setIndexPosition(idxPos[0], idxPos[1] + 1);
            else {
                setIndexPosition(idxPos[0], 0);
                center[1] = TOP_BOUNDARY;       
            }

            bInxPosUpdated = true;
        }
    }
}


void Sphere::draw() const {
	glPushMatrix();

	glTranslatef(center[0], center[1], center[2]);

	Vector4f emission = mtl.getEmission();
	Vector4f ambient = mtl.getAmbient();
	Vector4f diffuse = mtl.getDiffuse();
	Vector4f specular = mtl.getSpecular();

	glMaterialfv(GL_FRONT, GL_EMISSION, &emission[0]);
	glMaterialfv(GL_FRONT, GL_AMBIENT, &ambient[0]);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, &diffuse[0]);
	glMaterialfv(GL_FRONT, GL_SPECULAR, &specular[0]);
	glMaterialf(GL_FRONT, GL_SHININESS, mtl.getShininess());

	glutSolidSphere(radius, slice, stack);

	glPopMatrix();

}
