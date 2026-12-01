// HUD: sangre y monedas
#pragma once
#include "propiedades.h"

// posicion debajo de los corazones
#define HUD_X 20
#define HUD_Y 130
#define HUD_ANCHO 90 // ancho de cada segmento de sangre
#define HUD_ALTO 24

// cada segmento es 1 de sangre
void hud_sangre(Player *j)
{
    DrawText("SANGRE", HUD_X, HUD_Y, 20, WHITE);

    for (int i = 0; i < 3; i++)
    {
        int x = HUD_X + i * (HUD_ANCHO + 8);
        int y = HUD_Y + 28;

        // cuanto de este segmento esta lleno (de 0 a 1)
        float lleno = j->sangre - i;
        if (lleno < 0)
            lleno = 0;
        if (lleno > 1)
            lleno = 1;

        DrawRectangle(x, y, HUD_ANCHO, HUD_ALTO, Fade(BLACK, 0.6F));
        DrawRectangle(x, y, (int)(HUD_ANCHO * lleno), HUD_ALTO, RED);
        DrawRectangleLines(x, y, HUD_ANCHO, HUD_ALTO, WHITE);
    }
}

void hud_monedas(Player *j)
{
    int y = HUD_Y + 80;

    DrawCircle(HUD_X + 16, y + 16, 16, GOLD);
    DrawText(TextFormat("x %d", j->monedas), HUD_X + 42, y, 32, YELLOW);
}

// una sola funcion para todo el HUD
void hud_correr(Player *j)
{
    hud_sangre(j);
    hud_monedas(j);
}