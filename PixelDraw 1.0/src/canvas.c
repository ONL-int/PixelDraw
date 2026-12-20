#include "canvas.h"
#include <stdlib.h>
#include <stdbool.h>

static void drawchecker(const Canvas* canvas, float displayW, float displayH) {
	(void)displayW;
	(void)displayH;

	Color lightCheck = (Color){ 200,200,200,255 };
	Color darkCheck = (Color){ 150,150,150,255 };

	for (int y = 0; y < canvas->height; y++) {
		for (int x = 0; x < canvas->width; x++) {
			Color tilecolor = ((x + y) % 2 == 0) ? lightCheck : darkCheck;
			DrawRectangle(
				(int)(canvas->offsetX + x * canvas->pixelSize),
				(int)(canvas->offsetY + y * canvas->pixelSize),
				(int)canvas->pixelSize, (int)canvas->pixelSize, tilecolor
			);
		}
	}
}
static void drawGridoverlay(const Canvas* canvas, float displayW, float displatH) {
	if (!canvas->showGrid || canvas->pixelSize < 4.0f) return;
	if (canvas->showGrid && canvas->pixelSize >= 4.0f) {
		Color gridcolor = (Color){ 0,0,0,45 };

		for (int x = 0; x <= canvas->width; x++) {
			int lineX = (int)(canvas->offsetX + x * canvas->pixelSize);
			DrawLine(lineX, (int)canvas->offsetY, lineX, (int)(canvas->offsetY + displatH), gridcolor);

		}
		for (int y = 0; y <= canvas->height;y++) {
			int liney = (int)(canvas->offsetY + y * canvas->pixelSize);
			DrawLine((int)canvas->offsetX, liney, (int)(canvas->offsetX + displayW), liney, gridcolor);
		}
	}
}
static void drawcanavasborder(const Canvas* canvas,float displayW, float displayH) {
	DrawRectangleLines((int)canvas->offsetX - 1, (int)canvas->offsetY - 1, (int)displayW + 2, (int)displayH + 2, (Color) { 220, 220, 220, 255 });
}

Canvas CreateCanvas(int Width, int Height, int screenWidth, int screenHeight) {
	Canvas c = { 0 };
	c.width = Width;
	c.height = Height;
	c.pixels = (Color*)calloc((size_t)(Width * Height), sizeof(Color));
	Image tempImg = GenImageColor(Width, Height, BLANK);
	c.texture = LoadTextureFromImage(tempImg);
	UnloadImage(tempImg);
	SetTextureFilter(c.texture, TEXTURE_FILTER_POINT);
	c.needTexUpdate = true;

	c.pixelSize = 16.0f;
	c.showGrid = true;
	c.offsetX = (screenWidth - (Width * c.pixelSize)) / 2.0f;
	c.offsetY = (screenHeight - (Height * c.pixelSize)) / 2.0f;
	return c;

}
void SetCanvaspixel(Canvas* canvas, int x, int y, Color color) {
	if (canvas == NULL || canvas->pixels == NULL) {
		return;
	}
	if (x < 0 || x >= canvas->width || y < 0 || y >= canvas->height) {
		return;
	}
	int index = y * canvas->width + x;
	canvas->pixels[index] = color;
	canvas->needTexUpdate = true;
}
void syncTex(Canvas* canvas) {
	if (canvas == NULL) {
		return;
	}
	if (canvas->needTexUpdate) {
		UpdateTexture(canvas->texture, canvas->pixels);
		canvas->needTexUpdate = false;
	}
}
void destroy(Canvas* canvas) {
	if (canvas == NULL) return;
	if (canvas->texture.id > 0) {
		UnloadTexture(canvas->texture);
		canvas->texture.id = 0;
	}
	if (canvas->pixels != NULL) {
		free(canvas->pixels);
		canvas->pixels = NULL;
	}
}
void canvaslayout(Canvas* canvas, Rectangle viewport){
	if (canvas == NULL) return;
	float displayW = canvas->width * canvas->pixelSize;
	float displayH = canvas->height * canvas->pixelSize;
	canvas->offsetX = viewport.x + (viewport.width - displayW) * 0.5f;
	canvas->offsetY = viewport.y + (viewport.height - displayH) * 0.5f;
}
void canvasTogGrid(Canvas* canvas) {
	if (canvas == NULL) {
		return;
	}
	canvas->showGrid = !canvas->showGrid;
}
void drawcanvas (const Canvas* canvas){
	if (canvas == NULL) { return; }
	float displayW = canvas->width * canvas->pixelSize;
	float displayH = canvas->height * canvas->pixelSize;

	drawchecker(canvas, displayW, displayH);

	Rectangle src = { 0.0f, 0.0f, (float)canvas->width, (float)canvas->height };
	Rectangle destination = { canvas->offsetX, canvas->offsetY, canvas->width * canvas->pixelSize, canvas->height * canvas->pixelSize };
	DrawTexturePro(canvas->texture, src, destination, (Vector2) { 0.0f, 0.0f }, 0.0f, WHITE);
	drawGridoverlay(canvas, displayW, displayH);
	drawcanavasborder(canvas, displayW, displayH);
}

void drawCanvas(Canvas);
