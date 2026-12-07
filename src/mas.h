#pragma once
#include "propiedades.h"

#define PANTALLA_TIENDA 0

enum
{
    HAB_DASH = 0,
    HAB_VOLAR,
    HAB_SANGRE,
    HAB_CURAR,
    HAB_FUERZA,
    NUM_HAB
};

typedef struct Habilidad
{
    const char *nombre;
    const char *descripcion;
    int precio;
    bool comprada;
} _habilidad;

static Habilidad habilidades[NUM_HAB] = {
    {"Dash", "Impulso rapido hacia adelante (C)", 10, false},
    {"Murcielago", "Transformate y vuela (A)", 20, false},
    {"Lanza sangre", "Dispara un proyectil de sangre (F)", 30, false},
    {"Curacion", "Recupera 3 de vida, cuesta 2 sangre (S)", 40, false},
    {"Fortalecimiento", "Mas dano 15 seg, cuesta 1 sangre (D)", 50, false}};

static Rectangle tiendaIcono = {1720, 15, 180, 180};
static Texture2D tiendaTex = {0};
static bool tiendaAbierta = false;
static int tiendaSel = 0;

static void tienda_cargar()
{
    tiendaTex = LoadTexture("logo_tienda.png");
}

static void tienda_descargar()
{
    if (tiendaTex.id != 0)
    {
        UnloadTexture(tiendaTex);
    }
}

static bool tienda_abierta()
{
    return tiendaAbierta;
}

static bool tienda_tiene(int hab)
{
    return habilidades[hab].comprada;
}

static bool tienda_cerca(Player *j, int pantalla)
{
    return CheckCollisionRecs(j->rec, tiendaIcono);
}

static void tienda_actualizar(Player *j, int pantalla)
{
    bool teclaE = IsKeyPressed(KEY_E) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_TRIGGER_2);

    if (!tiendaAbierta)
    {
        bool clicEnIcono = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                           CheckCollisionPointRec(GetMousePosition(), tiendaIcono);

        if (teclaE || clicEnIcono)
        {
            tiendaAbierta = true;
            tiendaSel = 0;
        }
        return;
    }

    bool abajo = IsKeyPressed(KEY_DOWN) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
    bool arriba = IsKeyPressed(KEY_UP) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_UP);
    bool comprar = IsKeyPressed(KEY_ENTER) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);

    if (abajo)
    {
        tiendaSel = (tiendaSel + 1) % NUM_HAB;
        sonido_tocar("seleccion");
    }
    if (arriba)
    {
        tiendaSel = (tiendaSel + NUM_HAB - 1) % NUM_HAB;
        sonido_tocar("seleccion");
    }

    if (comprar)
    {
        Habilidad *h = &habilidades[tiendaSel];
        if (!h->comprada)
        {
            if (j->monedas >= h->precio)
            {
                j->monedas -= h->precio;
                h->comprada = true;
                sonido_tocar("seleccion");
            }
        }
    }

    if (teclaE || IsKeyPressed(KEY_BACKSPACE))
    {
        tiendaAbierta = false;
    }
}

static void tienda_dibujar_icono(Player *j, int pantalla)
{
    if (tiendaTex.id != 0)
    {
        DrawTexturePro(tiendaTex, {0, 0, (float)tiendaTex.width, (float)tiendaTex.height},
                       tiendaIcono, Vector2{0, 0}, 0.0f, WHITE);
    }
    else
    {
        DrawRectangleRec(tiendaIcono, GOLD);
    }

    DrawText("  [E] Tienda", (int)tiendaIcono.x + 25, (int)(tiendaIcono.y + tiendaIcono.height) + 5, 22, WHITE);
}

static void tienda_dibujar_menu(Player *j)
{
    if (!tiendaAbierta)
    {
        return;
    }

    int sw = 1920, sh = 1080;
    DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.6F));

    Rectangle panel = {sw / 2.0F - 350, sh / 2.0F - 320, 700, 640};
    DrawRectangleRec(panel, Fade(DARKGRAY, 0.95F));
    DrawRectangleLinesEx(panel, 4, GOLD);

    DrawText("TIENDA", (int)panel.x + 30, (int)panel.y + 20, 40, GOLD);
    DrawText(TextFormat("Monedas: %d", j->monedas),
             (int)panel.x + 450, (int)panel.y + 30, 28, YELLOW);

    for (int i = 0; i < NUM_HAB; i++)
    {
        Habilidad *h = &habilidades[i];
        int y = (int)panel.y + 100 + i * 90;

        Rectangle fila = {panel.x + 20, (float)y, panel.width - 40, 78};

        Color colorFila;
        if (i == tiendaSel)
        {
            colorFila = Fade(GOLD, 0.35F);
        }
        else
        {
            colorFila = Fade(BLACK, 0.4F);
        }
        DrawRectangleRec(fila, colorFila);

        if (i == tiendaSel)
        {
            DrawRectangleLinesEx(fila, 2, GOLD);
        }

        DrawText(h->nombre, (int)fila.x + 15, y + 10, 30, WHITE);
        DrawText(h->descripcion, (int)fila.x + 15, y + 46, 20, LIGHTGRAY);

        if (h->comprada)
        {
            DrawText("COMPRADO", (int)fila.x + 480, y + 25, 26, GREEN);
        }
        else
        {
            Color colorPrecio;
            if (j->monedas >= h->precio)
            {
                colorPrecio = YELLOW;
            }
            else
            {
                colorPrecio = RED;
            }
            DrawText(TextFormat("%d $", h->precio), (int)fila.x + 520, y + 25, 28, colorPrecio);
        }
    }

    DrawText("ARRIBA/ABAJO: elegir   ENTER / A: comprar   E / R2: salir",
             (int)panel.x + 30, (int)panel.y + 600, 20, LIGHTGRAY);
}

typedef struct Recompensa
{
    Rectangle rect;
    int valor;
    int recogida;
} _recompensa;

Recompensa rec0[] = {
    {{1040, 386, 28, 28}, 10, 0},
    {{1100, 386, 28, 28}, 10, 0},
    {{1160, 386, 28, 28}, 10, 0}};

Recompensa rec1[] = {
    {{1190, 386, 28, 28}, 10, 0},
    {{1250, 386, 28, 28}, 10, 0},
    {{1310, 386, 28, 28}, 10, 0}};

Recompensa rec2[] = {
    {{1540, 326, 28, 28}, 10, 0},
    {{1600, 326, 28, 28}, 10, 0},
    {{1660, 326, 28, 28}, 10, 0}};

Recompensa rec3[] = {
    {{790, 366, 28, 28}, 15, 0},
    {{850, 366, 28, 28}, 15, 0},
    {{910, 366, 28, 28}, 15, 0}};

Recompensa rec4[] = {
    {{980, 316, 28, 28}, 15, 0},
    {{1040, 316, 28, 28}, 15, 0},
    {{1100, 316, 28, 28}, 15, 0}};

Recompensa rec5[] = {
    {{970, 346, 28, 28}, 20, 0},
    {{1030, 346, 28, 28}, 20, 0},
    {{1090, 346, 28, 28}, 20, 0}};

Recompensa rec6[] = {
    {{920, 306, 28, 28}, 20, 0},
    {{980, 306, 28, 28}, 20, 0},
    {{1040, 306, 28, 28}, 20, 0}};

Recompensa rec7[] = {
    {{910, 356, 28, 28}, 25, 0},
    {{970, 356, 28, 28}, 25, 0},
    {{1030, 356, 28, 28}, 25, 0}};

void recompensas_pantalla(Player *j, Recompensa *lista, int cantidad)
{
    for (int i = 0; i < cantidad; i++)
    {
        if (lista[i].recogida == 0)
        {
            if (CheckCollisionRecs(j->rec, lista[i].rect))
            {
                j->monedas += lista[i].valor;
                lista[i].recogida = 1;
                sonido_tocar("seleccion");
            }
            else
            {
                int cx = (int)(lista[i].rect.x + lista[i].rect.width / 2);
                int cy = (int)(lista[i].rect.y + lista[i].rect.height / 2);
                DrawCircle(cx, cy, 14, GOLD);
                DrawCircle(cx, cy, 9, YELLOW);
            }
        }
    }
}

void recompensas_correr(Player *j, int pantalla)
{
    if (pantalla == 0)
    {
        recompensas_pantalla(j, rec0, sizeof(rec0) / sizeof(rec0[0]));
    }
    if (pantalla == 1)
    {
        recompensas_pantalla(j, rec1, sizeof(rec1) / sizeof(rec1[0]));
    }
    if (pantalla == 2)
    {
        recompensas_pantalla(j, rec2, sizeof(rec2) / sizeof(rec2[0]));
    }
    if (pantalla == 3)
    {
        recompensas_pantalla(j, rec3, sizeof(rec3) / sizeof(rec3[0]));
    }
    if (pantalla == 4)
    {
        recompensas_pantalla(j, rec4, sizeof(rec4) / sizeof(rec4[0]));
    }
    if (pantalla == 5)
    {
        recompensas_pantalla(j, rec5, sizeof(rec5) / sizeof(rec5[0]));
    }
    if (pantalla == 6)
    {
        recompensas_pantalla(j, rec6, sizeof(rec6) / sizeof(rec6[0]));
    }
    if (pantalla == 7)
    {
        recompensas_pantalla(j, rec7, sizeof(rec7) / sizeof(rec7[0]));
    }
}

void recompensas_reiniciar()
{
    for (int i = 0; i < (int)(sizeof(rec0) / sizeof(rec0[0])); i++)
    {
        rec0[i].recogida = 0;
    }
    for (int i = 0; i < (int)(sizeof(rec1) / sizeof(rec1[0])); i++)
    {
        rec1[i].recogida = 0;
    }
    for (int i = 0; i < (int)(sizeof(rec2) / sizeof(rec2[0])); i++)
    {
        rec2[i].recogida = 0;
    }
    for (int i = 0; i < (int)(sizeof(rec3) / sizeof(rec3[0])); i++)
    {
        rec3[i].recogida = 0;
    }
    for (int i = 0; i < (int)(sizeof(rec4) / sizeof(rec4[0])); i++)
    {
        rec4[i].recogida = 0;
    }
    for (int i = 0; i < (int)(sizeof(rec5) / sizeof(rec5[0])); i++)
    {
        rec5[i].recogida = 0;
    }
    for (int i = 0; i < (int)(sizeof(rec6) / sizeof(rec6[0])); i++)
    {
        rec6[i].recogida = 0;
    }
    for (int i = 0; i < (int)(sizeof(rec7) / sizeof(rec7[0])); i++)
    {
        rec7[i].recogida = 0;
    }
}