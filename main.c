#include <psp2/kernel/processmgr.h>
#include <psp2/display.h>
#include <psp2/ctrl.h>
#include <stdio.h>

#define SCREEN_W 960
#define SCREEN_H 544
#define BUF_WIDTH 960

// Наш буфер (видеопамять)
unsigned int frameBuffer[BUF_WIDTH * SCREEN_H] __attribute__((aligned(0x1000)));

// Функция для рисования прямоугольника
void drawRect(int x, int y, int w, int h, unsigned int color) {
    if (x >= SCREEN_W || y >= SCREEN_H || x + w <= 0 || y + h <= 0) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > SCREEN_W) w = SCREEN_W - x;
    if (y + h > SCREEN_H) h = SCREEN_H - y;
    
    unsigned int *ptr = &frameBuffer[y * BUF_WIDTH + x];
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) ptr[j] = color;
        ptr += BUF_WIDTH;
    }
}

// Очень простой "шрифт" для вывода цифр (счетчик)
void drawScore(int score, int x, int y) {
    // Для простоты выводим счетчик в виде полоски прогресса или блоков
    // (В реальной игре здесь был бы шрифт, но мы пока без него)
    for (int i = 0; i < score % 50; i++) {
        drawRect(x + i * 10, y, 8, 20, 0xFFFFFFFF);
    }
}

int main() {
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    SceCtrlData pad;
    int score = 0;
    int buttonReleased = 1; // Защита от зажатия кнопки

    while (1) {
        sceCtrlPeekBufferPositive(0, &pad, 1);
        
        // Очистка экрана (темно-синий фон)
        for (int i = 0; i < BUF_WIDTH * SCREEN_H; i++) frameBuffer[i] = 0xFF0A0A2A;

        // Логика клика
        if ((pad.buttons & SCE_CTRL_CROSS) && buttonReleased) {
            score++;
            buttonReleased = 0;
        }
        if (!(pad.buttons & SCE_CTRL_CROSS)) {
            buttonReleased = 1;
        }

        // Отрисовка кнопки (большой зеленый квадрат в центре)
        int btnX = SCREEN_W / 2 - 100;
        int btnY = SCREEN_H / 2 - 100;
        
        // Свечение кнопки при нажатии
        if (!buttonReleased) {
            drawRect(btnX - 10, btnY - 10, 220, 220, 0x8800FF00);
        }
        
        // Сама кнопка
        drawRect(btnX, btnY, 200, 200, 0xFF000000); // Контур
        drawRect(btnX + 4, btnY + 4, 192, 192, 0xFF00FF00); // Тело

        // Текст "Нажми X" (просто белые полоски для имитации текста)
        for (int i = 0; i < 5; i++) drawRect(btnX + 20 + i*30, btnY + 80, 20, 40, 0xFFFFFFFF);
        
        // Отрисовка счета в углу
        drawScore(score, 50, 50);

        // Вывод на экран
        sceDisplaySetFrameBuf(frameBuffer, BUF_WIDTH, SCE_DISPLAY_PIXELFORMAT_A8B8G8R8, SCE_DISPLAY_SETBUF_NEXTFRAME);
        sceDisplayWaitVblankStart();
    }
    return 0;
}
