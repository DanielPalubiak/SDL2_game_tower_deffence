#ifndef CONFIG_H
#define CONFIG_H

#define WINDOW_WIDTH 1024
#define WINDOW_HEIGHT 768
#define TILE_SIZE 64
#define LEVEL1_PATH "assets/maps/lvl1.txt"
#define M_PI 3.14159265358979323846

#define FRAME_WIDTH 64
#define FRAME_HEIGHT 64

#define MAX_ENEMIES 64
#define MAX_WAYPOINTS 16

#define FRAME_MS 100

#define BTN_W 250
#define BTN_H 50
#define BTN_GAP 20
#define BTN_X ((WINDOW_WIDTH - BTN_W) / 2)
#define BTN_Y ((WINDOW_HEIGHT - (2 * BTN_H + BTN_GAP)) / 2)

#define HUD_ICON 48
#define HUD_PAD 30
#define HUD_MARGIN 30

#define ANIM_FRAME_TIME 0.12f

#define MAX_TURRETS 16

#define BUILD_MENU_PADDING 8
#define BUILD_MENU_GAP 8

#define WAVE_COUNT 10

#endif