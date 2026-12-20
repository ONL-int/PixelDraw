#include "canvas.h"


int main(void) {
	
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
		
		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
			Vector2 mouse = GetMousePosition();
			int gridx = (int)((mouse.x - canvas.offsetX) / canvas.pixelSize);
			int gridy = (int)((mouse.y - canvas.offsetY) / canvas.pixelSize);
			SetCanvaspixel(&canvas, gridx, gridy, BLUE);
		}
		syncTex(&canvas);
		BeginDrawing();
		ClearBackground((Color) { 32, 32, 36, 255 });
		
		


	}
	destroy(&canvas);
	CloseWindow();
	return 0;
}