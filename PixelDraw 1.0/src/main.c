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
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);

	InitWindow(1280, 800, "PixelDraw");
	SetWindowMinSize(1024, 700);
	SetTargetFPS(60);
	Canvas canvas = CreateCanvas(32, 32, GetScreenWidth(), GetScreenHeight());
	int maxX = canvas.width - 1;
	int maxY = canvas.height - 1;
	SetCanvaspixel(&canvas, 0, 0, RED);
	SetCanvaspixel(&canvas, maxX, 0, GREEN);
	SetCanvaspixel(&canvas, 0, maxY, BLUE);
	SetCanvaspixel(&canvas, maxX, maxY, YELLOW);
	Color semiTransparent = { 255,255,255,128 };
	SetCanvaspixel(&canvas, canvas.width / 2, canvas.height / 2, semiTransparent);
	while (!WindowShouldClose())
	{
		int screenWidth = GetScreenWidth();
		int screenHeight = GetScreenHeight();
		float canvasDisplayWidth = canvas.width * canvas.pixelSize;
		float canvasDisplayHeight = canvas.height * canvas.pixelSize;
		canvas.offsetX = (screenWidth - canvasDisplayWidth) * 0.5f;
		canvas.offsetY = (screenHeight - canvasDisplayHeight) * 0.5f; 

		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
			Vector2 mouse = GetMousePosition();
			int gridx = (int)((mouse.x - canvas.offsetX) / canvas.pixelSize);
			int gridy = (int)((mouse.y - canvas.offsetY) / canvas.pixelSize);
			SetCanvaspixel(&canvas, gridx, gridy, BLUE);


		}
		syncTex(&canvas);
		BeginDrawing();
		ClearBackground((Color) { 32, 32, 36, 255 });
		Color lightCheck = (Color){ 200,200,200,255 };
		Color darkCheck = (Color){ 150,150,150,255 };

		for (int y = 0; y < canvas.height; y++) {
			for (int x = 0; x < canvas.width; x++) {
				Color tilecolor = ((x + y) % 2 == 0) ? lightCheck : darkCheck;
				DrawRectangle(
					(int)(canvas.offsetX + x * canvas.pixelSize),
					(int)(canvas.offsetY + y * canvas.pixelSize),
					(int)canvas.pixelSize, (int)canvas.pixelSize, tilecolor
				);
			}
		}
		Rectangle src = { 0.0f, 0.0f, (float)canvas.width, (float)canvas.height };
		Rectangle destination = { canvas.offsetX, canvas.offsetY, canvas.width * canvas.pixelSize, canvas.height * canvas.pixelSize };
		DrawTexturePro(canvas.texture, src, destination, (Vector2){0.0f,0.0f}, 0.0f, WHITE);
		if (canvas.showGrid && canvas.pixelSize >= 4.0f) {
			Color gridcolor = (Color){ 0,0,0,45 };

			for (int x = 0; x <= canvas.width; x++) {
				int lineX = (int)(canvas.offsetX + x * canvas.pixelSize);
				DrawLine(lineX, (int)canvas.offsetY, lineX, (int)(canvas.offsetY + canvasDisplayHeight), gridcolor);

			}
			for (int y = 0; y <= canvas.height;y++) {
				int liney = (int)(canvas.offsetY + y * canvas.pixelSize);
				DrawLine((int)canvas.offsetX, liney, (int)(canvas.offsetX + canvasDisplayWidth), liney, gridcolor);
			}
		}
		DrawRectangleLines((int)canvas.offsetX - 1, (int)canvas.offsetY - 1, (int)canvasDisplayWidth + 2, (int)canvasDisplayHeight + 2, (Color) { 220, 220, 220, 255 });
		EndDrawing();


	}
	destroy(&canvas);
	CloseWindow();
	return 0;
}