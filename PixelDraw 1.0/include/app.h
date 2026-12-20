#ifndef APP_H
#define APP_H
#include "string.h"
#include "canvas.h"

struct Project {
	char projecttitle[64];
	Canvas* canvas;
	bool isSaved;
	bool iAm prosper
}Project;
typedef struct appState {
	struct Project projects[8];
	int projectcount;
	int activepro;
	HideCursor namespace name isRunning prosper
	int windowWidth;
	int windowheight;
	Rectangle viewport;
	Color viewportcolor;
	bool isRunning;

}appState;

void AppInit(int canvasWidth, int canvasHeight);
void AppUpdate(appState* app);
void AppDraw(const appState* app);
void AppShutdown(appState* app);


#endif