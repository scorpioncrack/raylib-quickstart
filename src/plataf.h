// PLATAFORMAS (libreria autocontenida)
// Dibuja las plataformas de la pantalla actual repitiendo la textura en mosaico
// en vez de estirarla. Usa el mismo arreglo que ya usa el juego: escenario[].
#pragma once
#include "propiedades.h"
#include <cmath>

// ---------- configuracion ----------
#define PLAT_TILE 64.0F // tamano en pantalla de cada cuadro (tu textura es de 64x64: 64 = 1:1, 128 = el doble)

static Texture2D platTex = {0};

// ---------- carga / descarga ----------
static void plataformas_cargar()
{
    platTex = LoadTexture("plataforma.png");
    if (platTex.id != 0)
        SetTextureFilter(platTex, TEXTURE_FILTER_POINT); // pixeles nitidos, sin lineas entre cuadros
}

static void plataformas_descargar()
{
    if (platTex.id != 0)
        UnloadTexture(platTex);
}

// ---------- dibujo ----------
// dibuja UNA plataforma repitiendo la textura; los cuadros del borde se recortan
static void plataformas_dibujar_una(Rectangle r)
{
    if (platTex.id == 0)
    {
        DrawRectangleRec(r, DARKGRAY); // marcador si no existe plataforma.png
        return;
    }

    for (float y = 0; y < r.height; y += PLAT_TILE)
    {
        float th = fminf(PLAT_TILE, r.height - y);
        for (float x = 0; x < r.width; x += PLAT_TILE)
        {
            float tw = fminf(PLAT_TILE, r.width - x);

            // parte de la textura que cabe en este cuadro (recorta sin deformar)
            Rectangle origen = {0, 0,
                                platTex.width * (tw / PLAT_TILE),
                                platTex.height * (th / PLAT_TILE)};
            Rectangle destino = {r.x + x, r.y + y, tw, th};

            DrawTexturePro(platTex, origen, destino, Vector2{0, 0}, 0.0f, WHITE);
        }
    }
}

static void plataformas_dibujar()
{
    for (int i = 0; i < numObjetos; i++)
        plataformas_dibujar_una(escenario[i].rect);
}

// ---------- UNA SOLA FUNCION PARA TODA LA LIBRERIA ----------
static void plataformas_correr()
{
    static bool cargado = false;
    if (!cargado)
    {
        plataformas_cargar(); // se carga sola la primera vez
        cargado = true;
    }
    plataformas_dibujar();
}