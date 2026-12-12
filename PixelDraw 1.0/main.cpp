#include "raylib.h"
#include <stdlib.h>
#include <stdbool.h>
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
Canvas CreateCanvas(int Width, int Height, int screenWidth, int screenHeight) {
	Canvas c = { 0 };
	c.width = Width;
	c.height = Height;
	c.pixels = (Color*)calloc((size_t)(Width*Height), sizeof(Color));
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
void syncTex(Canvas * canvas) {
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



int main(void) {
	//Canvas myCanvas = CreateCanvas(32, 32, 1280, 800);

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);

	InitWindow(1280, 800, "PixelDraw");
	SetWindowMinSize(1024, 700);
	//SetWindowMaxSize(4096, 4096);
	SetTargetFPS(60);
	Canvas canvas = CreateCanvas(32, 32, GetScreenWidth(), GetScreenHeight());
	//Vector2 circleposition = { (float)1000 / 2, (float)700 / 2 };
	//SetExitKey(KEY_NULL);
	while (!WindowShouldClose())
	{
		//BeginDrawing();
		//ClearBackground(BLACK);
		//DrawText("WElcome to PixelDraw", 300, 300, 30, RAYWHITE);
		////DrawCircleV(circleposition, 40, YELLOW);
		//EndDrawing();

	}
	CloseWindow();
	return 0;
}