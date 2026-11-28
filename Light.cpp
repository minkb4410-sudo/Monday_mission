#include "Light.h"
#include <GL/freeglut.h>

Light::Light(float x, float y, float z, int L_ID) : pos(x, y, z), lightID(L_ID) {
	ambient = Vector4f(0.2f, 0.2f, 0.2f, 1.0f);
	diffuse = Vector4f(0.8f, 0.8f, 0.8f, 1.0f);
	specular = Vector4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void Light::setAmbient(float r, float g, float b, float a) {
	ambient.setPos(r, g, b, a);
}

void Light::setDiffuse(float r, float g, float b, float a) {
	diffuse.setPos(r, g, b, a);
}

void Light::setSpecular(float r, float g, float b, float a) {
	specular.setPos(r, g, b, a);
}

Vector4f Light::getAmbient() const {
	return ambient;
}

Vector4f Light::getDiffuse() const {
	return diffuse;
}

Vector4f Light::getSpecular() const {
	return specular;
}

int Light::getID() const {
	return lightID;
}

void Light::draw() const {
    GLfloat position[] = { pos[0], pos[1], pos[2], 1.0f };

    GLfloat amb[] = {
        ambient[0], ambient[1], ambient[2], ambient[3]
    };

    GLfloat diff[] = {
        diffuse[0], diffuse[1], diffuse[2], diffuse[3]
    };

    GLfloat spec[] = {
        specular[0], specular[1], specular[2], specular[3]
    };

    glEnable(lightID);

    glLightfv(lightID, GL_POSITION, position);
    glLightfv(lightID, GL_AMBIENT, amb);
    glLightfv(lightID, GL_DIFFUSE, diff);
    glLightfv(lightID, GL_SPECULAR, spec);
}