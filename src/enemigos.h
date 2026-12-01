// ENEMIGOS ANIMADOS (libreria autocontenida)
// Dibuja a los enemigos de la pantalla actual con su hoja de sprites.
// No cambia la logica: movimiento, colision y dano siguen en eventos.h.
#pragma once
#include <cmath> // fabsf
#include "propiedades.h"

// ---------- configuracion ----------
#define ENE_PANTALLAS 3 // cuantas pantallas tiene el juego
#define ENE_FRAMES 4    // cuadros de animacion por hoja (en una sola fila)
#define ENE_PASO 0.12F  // segundos por cuadro (menor = aletea mas rapido)
#define ENE_ESCALA 1.5F // tamano del sprite (la caja de colision no cambia)
#define ENE_VER_CAJA 0  // 1 = dibuja la caja de colision encima, para ajustar

// Hoja de sprites de los enemigos de cada pantalla (NULL = usa el rectangulo de color)
// Para agregar otro enemigo: pon su archivo en la pantalla que corresponda.
static const char *eneArchivo[ENE_PANTALLAS] = {
    "enemigos/enemigo1.png", // pantalla 0
    "enemigos/enemigo2.png", // pantalla 1
    "enemigos/enemigo3.png"};
static const int eneFrames[ENE_PANTALLAS] = {ENE_FRAMES, ENE_FRAMES, 1};
static const float eneEscala[ENE_PANTALLAS] = {ENE_ESCALA, ENE_ESCALA, 0.8F};

static Texture2D eneTex[ENE_PANTALLAS] = {};

// ---------- carga / descarga ----------
static void enemigos_cargar()
{
    for (int i = 0; i < ENE_PANTALLAS; i++)
    {
        if (eneArchivo[i] != NULL)
        {
            eneTex[i] = LoadTexture(eneArchivo[i]);
            if (eneTex[i].id != 0)
                SetTextureFilter(eneTex[i], TEXTURE_FILTER_POINT); // pixeles nitidos
        }
    }
}

static void enemigos_descargar()
{
    for (int i = 0; i < ENE_PANTALLAS; i++)
    {
        if (eneTex[i].id != 0)
            UnloadTexture(eneTex[i]);
    }
}

// ---------- dibujo ----------
static void enemigos_dibujar_uno(Texture2D tex, Enemigo *e, int indice, int frames, float escala)
{
    // si no hay sprite para esta pantalla, queda el rectangulo de siempre
    if (tex.id == 0)
    {
        DrawRectangleRec(e->base.rec, e->color);
        return;
    }

    float anc = tex.width / (float)frames;
    float alt = (float)tex.height;

    // cada enemigo va desfasado para que no aleteen todos igual
    int cuadro = ((int)(GetTime() / ENE_PASO) + indice) % frames;

    // voltear segun la direccion en la que camina
    float anchoOrigen = (e->base.dir < 0) ? -anc : anc;
    Rectangle origen = {cuadro * anc, 0, anchoOrigen, alt};

    // pies en el borde de abajo de la caja, centrado
    float w = anc * escala;
    float h = alt * escala;
    Rectangle destino = {e->base.rec.x + e->base.rec.width / 2 - w / 2,
                         e->base.rec.y + e->base.rec.height - h, w, h};

    DrawTexturePro(tex, origen, destino, Vector2{0, 0}, 0.0f, WHITE);

#if ENE_VER_CAJA
    DrawRectangleLinesEx(e->base.rec, 2, RED);
#endif
}

static void enemigos_dibujar(int pantalla)
{
    Texture2D tex = {};
    int frames = ENE_FRAMES;
    float escala = ENE_ESCALA;
    if (pantalla >= 0 && pantalla < ENE_PANTALLAS)
    {
        tex = eneTex[pantalla];
        frames = eneFrames[pantalla];
        escala = eneEscala[pantalla];
    }

    for (int i = 0; i < numEnemigos; i++)
    {
        if (lista_enemigos[i].estado)
            enemigos_dibujar_uno(tex, &lista_enemigos[i], i, frames, escala);
    }
}

// ---------- UNA SOLA FUNCION PARA TODA LA LIBRERIA ----------
static void enemigos_correr(int pantalla)
{
    static bool cargado = false;
    if (!cargado)
    {
        enemigos_cargar(); // se carga sola la primera vez
        cargado = true;
    }
    enemigos_dibujar(pantalla);
}