#include "Material.h"


Material::Material() : shininess(0.0f) {
	emission = Vector4f(0.0f, 0.0f, 0.0f, 1.0f);
	ambient = Vector4f(0.2f, 0.2f, 0.2f, 1.0f);
	diffuse = Vector4f(0.8f, 0.8f, 0.8f, 1.0f);
	specular = Vector4f(1.0f, 1.0f, 1.0f, 1.0f);
}


void Material::setEmission(float r, float g, float b, float a) {
    emission.setPos(r, g, b, a);
}

void Material::setAmbient(float r, float g, float b, float a) {
    ambient.setPos(r, g, b, a);
}

void Material::setDiffuse(float r, float g, float b, float a) {
    diffuse.setPos(r, g, b, a);
}

void Material::setSpecular(float r, float g, float b, float a) {
    specular.setPos(r, g, b, a);
}

void Material::setShininess(float sh) {
    shininess = sh;
}

Vector4f Material::getEmission() const {
    return emission;
}

Vector4f Material::getAmbient() const {
    return ambient;
}

Vector4f Material::getDiffuse() const {
    return diffuse;
}

Vector4f Material::getSpecular() const {
    return specular;
}

float Material::getShininess() const {
    return shininess;
}