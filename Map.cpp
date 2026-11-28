#include "Map.h"
#include <GL/freeglut.h>


Block::Block() : width(0.0f), height(0.0f) {}
Block::Block(float x, float y, float z, float w, float h) : Shape3D(x, y, z), width(w), height(h) {}

void Block::setWidth(float w) {
	width = w;
}

void Block::setHeight(float h) {
	height = h;
}

float Block::getWidth() const {
	return width;
}

float Block::getHeight() const {
	return height;
}

void Block::draw() const{
	glNormal3f(0.0f, 0.0f, 1.0f);
	glBegin(GL_LINE_LOOP);
	glVertex3f(center[0] - width / 2.0f, center[1] - height / 2.0f, center[2]);
	glVertex3f(center[0] + width / 2.0f, center[1] - height / 2.0f, center[2]);
	glVertex3f(center[0] + width / 2.0f, center[1] + height / 2.0f, center[2]);
	glVertex3f(center[0] - width / 2.0f, center[1] + height / 2.0f, center[2]);
	glEnd();
}



Map::Map() {
	createMap();
}
void Map::createMap() {
	for (int r = 0; r < NUM_ROW; ++r) {
		for (int c = 0; c < NUM_COL; ++c) {
			float x = LEFT_BOUNDARY + c * BLOCK_SIZE;
			float y = TOP_BOUNDARY - r * BLOCK_SIZE;

			blocks[r][c].setCenter(x, y, 0.0f);
			blocks[r][c].setWidth(BLOCK_SIZE);
			blocks[r][c].setHeight(BLOCK_SIZE);
		}
	}
}

const Block& Map::getBlock(int r, int c) const {
	return blocks[r][c];
}

void Map::draw() const {
	for (int r = 0; r < NUM_ROW; ++r) {
		for (int c = 0; c < NUM_COL; ++c) {
			blocks[r][c].draw();
		}
	}


}