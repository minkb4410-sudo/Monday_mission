#pragma once
 
#include "Sphere.h"
#include "Constants.h"

#include <array>

/* Block class */
class Block : public Shape3D
{
public:
	Block();
	Block(float x, float y, float z, float w, float h);

	void setWidth(float w);
	void setHeight(float h);

	float getWidth() const;
	float getHeight() const;

	virtual void draw() const;

private:
	float width, height;
};

/* Map class */
class Map
{
public:
	Map();

	void createMap();

	const Block& getBlock(int r, int c) const;

	void draw() const;

private:
	std::array<std::array<Block, NUM_COL>, NUM_ROW>  blocks;
};