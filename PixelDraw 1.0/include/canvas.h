#ifndef CANVAS_H
#define CANVAS_H
#include "raylib.h"

typedef struct Canvas
{
	int width;
	int height;
	Texture2D texture;
	Color* pixels;
	bool needTexUpdate;
	float offsetX;
	float offsetY;
	float pixelSize;
	bool showGrid;

} Canvas;

Canvas CreateCanvas(int Width, int Height, int screenWidth, int screenHeight);
void SetCanvaspixel(Canvas* canvas, int x, int y, Color color);
void syncTex(Canvas* c);
void destroy(Canvas* canvas);
void canvaslayout(Canvas* canvas, Rectangle viewport);
void drawCanvas(const Canvas*  canvas);
void canvasTogGrid(Canvas* canvas);


#endif