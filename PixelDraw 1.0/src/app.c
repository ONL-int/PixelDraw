#include "app.h"
#include <string.h>

static void Tpixel(Canvas* canvas) {
	int maxX = canvas->width - 1;
	int maxY = canvas->height - 1;
	SetCanvaspixel(canvas, 0, 0, RED);
}
void AppInit(appState* app) {
	if (app == NULL) return;
	memset(app, 0, sizeof(appState));
	SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
	InitWindow(1280, 800, "PixelDraw");
	SetWindowMinSize(1024, 700);
	SetTargetFPS(60);
	SetExitKey(KEY_NULL);
	app->windowWidth = GetScreenWidth();
	app->windowheight = GetScreenHeight();
	app->viewport = (Rectangle){
		0.0f,0.0f,(float)app->windowWidth,app->windowheight
	};
	app->viewportcolor = (Color){ 33,33,33,255 };

	struct Project* pro0 = &app->projects[0];
	pro0->canvas = CreateCanvas(32, 32);
	strncpy(pro0->projecttitle, "untitled", 60 );
	pro0->projecttitle[60] = '\0';
	pro0->isSaved = false;
	Tpixel(&pro0->canvas);
	viewport
	

}