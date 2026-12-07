#pragma once
#include "eventos.h"
#include "jefe_final.h"

#define FILAS 3
#define ESCALA_SPRITE 0.8f
enum
{
    FILA_QUIETO = 0,
    FILA_CORRER = 1,
    FILA_SALTO = 2
};

#define FMUR 4
#define MURW 90.0f

#define GOLPE_CUADROS 4
#define GOLPE_DURACION 0.15F
#define GOLPE_ESCALA 4.5F

#define HUD_X 20
#define HUD_Y 130
#define HUD_ANCHO 90
#define HUD_ALTO 24

#define PLAT_TILE 64.0F
#define PLAT_ATASCO_MAX 150

#define ENE_PASO 0.12F
#define ENE_VER_CAJA 0

#define MAX_CLASIFICACIONES 10

Texture2D texJug, texMur, platTex;
Texture2D corazon_rojo, corazon_oscuro, golpe_text;
Texture2D frascoMurcTex;
Texture2D lanza_text;
Texture2D fondoMenuTex;

static const char *eneArc[NUM_TIPOS_ENE] = {
    "enemigos/enemigo1.png",
    "enemigos/enemigo2.png",
    "enemigos/enemigo3.png"};
static const int eneFrm[NUM_TIPOS_ENE] = {4, 4, 1};
static const float eneEsc[NUM_TIPOS_ENE] = {1.5F, 1.5F, 0.8F};

Texture2D eneTex[NUM_TIPOS_ENE];

float tmu = 0.0f;
int fmu = 0;

enum
{
    ESTADO_MENU,
    ESTADO_JUEGO,
    ESTADO_CLASIFICACIONES,
    ESTADO_OPCIONES,
    ESTADO_GAMEOVER,
    ESTADO_VICTORIA
};
enum
{
    OPC_JUGAR,
    OPC_CLASIFICACIONES,
    OPC_OPCIONES,
    OPC_SALIR,
    NUM_OPC
};
int estado = ESTADO_MENU;
bool salir = false;
bool partidaIniciada = false;
int menuSel = 0;
int gameOverSel = 0;
int victoriaSel = 0;

static void filtro(Texture2D tex, int tipo)
{
    if (tex.id != 0)
    {
        SetTextureFilter(tex, tipo);
    }
}

void visuales_cargar()
{
    texJug = LoadTexture("protagonista/personaje_principal.png");
    texMur = LoadTexture("protagonista/personaje_volar.png");
    fondos[0] = LoadTexture("fondo1.png");
    fondos[1] = LoadTexture("fondo1.png");
    fondos[2] = LoadTexture("fondo2.png");
    fondos[3] = LoadTexture("fondo2.png");
    fondos[4] = LoadTexture("fondo3.png");
    fondos[5] = LoadTexture("fondo3.png");
    fondos[6] = LoadTexture("fondo4.png");
    fondos[7] = LoadTexture("fondo5.png");
    fondos[8] = LoadTexture("fondojefe.png");

    corazon_rojo = LoadTexture("vida/vida_llena.png");
    corazon_oscuro = LoadTexture("vida/vida_vacia.png");
    golpe_text = LoadTexture("efectos/golpe.png");
    platTex = LoadTexture("plataforma.png");
    frascoMurcTex = LoadTexture("frasco_murcielago.png");
    lanza_text = LoadTexture("efectos/lanza.png");
    fondoMenuTex = LoadTexture("fondo_menu.png");

    filtro(lanza_text, TEXTURE_FILTER_POINT);
    filtro(frascoMurcTex, TEXTURE_FILTER_POINT);
    filtro(texJug, TEXTURE_FILTER_BILINEAR);
    filtro(texMur, TEXTURE_FILTER_BILINEAR);
    filtro(golpe_text, TEXTURE_FILTER_POINT);
    filtro(platTex, TEXTURE_FILTER_POINT);

    texJefe = LoadTexture("enemigos/jefe_final.png");
    texOndaPiso = LoadTexture("efectos/onda_piso.png");
    filtro(texJefe, TEXTURE_FILTER_POINT);
    filtro(texOndaPiso, TEXTURE_FILTER_POINT);

    for (int i = 0; i < NUM_TIPOS_ENE; i++)
    {
        eneTex[i] = LoadTexture(eneArc[i]);
        filtro(eneTex[i], TEXTURE_FILTER_POINT);
    }

    areas[0].rect = {0.0F, 0.0F, 10.0F, (float)LARGO_pantalla};
    areas[1].rect = {(float)(ANCHO_PANTALLA - 10), 0.0F, 10.0F, (float)LARGO_pantalla};

    tienda_cargar();
    jefe_iniciar();
}

void visuales_descargar()
{
    tienda_descargar();
    UnloadTexture(fondos[0]);
    UnloadTexture(fondos[1]);
    UnloadTexture(fondos[8]);
    UnloadTexture(texJug);
    UnloadTexture(texMur);
    UnloadTexture(corazon_rojo);
    UnloadTexture(corazon_oscuro);
    UnloadTexture(golpe_text);
    UnloadTexture(platTex);
    UnloadTexture(fondoMenuTex);
    UnloadTexture(texJefe);
    UnloadTexture(texOndaPiso);
    for (int i = 0; i < NUM_TIPOS_ENE; i++)
    {
        UnloadTexture(eneTex[i]);
    }
}

void cargar(int pan)
{
    if (pan == 0)
    {
        escenario = esc0;
        numObjetos = sizeof(esc0) / sizeof(esc0[0]);
        lista_enemigos = ene0;
        numEnemigos = sizeof(ene0) / sizeof(ene0[0]);
    }
    if (pan == 1)
    {
        escenario = esc1;
        numObjetos = sizeof(esc1) / sizeof(esc1[0]);
        lista_enemigos = ene1;
        numEnemigos = sizeof(ene1) / sizeof(ene1[0]);
    }
    if (pan == 2)
    {
        escenario = esc2;
        numObjetos = sizeof(esc2) / sizeof(esc2[0]);
        lista_enemigos = ene2;
        numEnemigos = sizeof(ene2) / sizeof(ene2[0]);
    }
    if (pan == 3)
    {
        escenario = esc3;
        numObjetos = sizeof(esc3) / sizeof(esc3[0]);
        lista_enemigos = ene3;
        numEnemigos = sizeof(ene3) / sizeof(ene3[0]);
    }
    if (pan == 4)
    {
        escenario = esc4;
        numObjetos = sizeof(esc4) / sizeof(esc4[0]);
        lista_enemigos = ene4;
        numEnemigos = sizeof(ene4) / sizeof(ene4[0]);
    }
    if (pan == 5)
    {
        escenario = esc5;
        numObjetos = sizeof(esc5) / sizeof(esc5[0]);
        lista_enemigos = ene5;
        numEnemigos = sizeof(ene5) / sizeof(ene5[0]);
    }
    if (pan == 6)
    {
        escenario = esc6;
        numObjetos = sizeof(esc6) / sizeof(esc6[0]);
        lista_enemigos = ene6;
        numEnemigos = sizeof(ene6) / sizeof(ene6[0]);
    }
    if (pan == 7)
    {
        escenario = esc7;
        numObjetos = sizeof(esc7) / sizeof(esc7[0]);
        lista_enemigos = ene7;
        numEnemigos = sizeof(ene7) / sizeof(ene7[0]);
    }
    if (pan == 8)
    {
        escenario = esc8;
        numObjetos = sizeof(esc8) / sizeof(esc8[0]);
        lista_enemigos = NULL;
        numEnemigos = 0;
        jefe_iniciar();
    }
    lanzaDuracion = 0;
    balaDuracion = 0;
}

void pantallas(Player *jugador)
{
    if (CheckCollisionRecs(areas[1].rect, jugador->rec))
    {
        if (fondo_inicial < NUM_FONDOS - 1)
        {
            jugador->pos.x = 40;
            jugador->rec.x = 40;
            fondo_inicial++;
            cargar(fondo_inicial);
        }
        else
        {
            jugador->pos.x = areas[1].rect.x - jugador->rec.width;
            jugador->rec.x = jugador->pos.x;
        }
    }

    if (fondo_inicial == 0)
    {
        if (jugador->rec.x < 0)
        {
            jugador->pos.x = 0;
            jugador->rec.x = 0;
        }
    }
    else
    {
        if (CheckCollisionRecs(areas[0].rect, jugador->rec))
        {
            jugador->pos.x = ANCHO_PANTALLA - jugador->rec.width - 40;
            jugador->rec.x = jugador->pos.x;
            fondo_inicial--;
            cargar(fondo_inicial);
        }
    }
}

void fondo1(Texture2D fondo_text)
{
    Rectangle ori = {0, 0, (float)fondo_text.width, (float)fondo_text.height};
    Rectangle des = {0, 0, (float)ANCHO_PANTALLA, (float)LARGO_pantalla};
    DrawTexturePro(fondo_text, ori, des, Vector2{0, 0}, 0.0f, WHITE);
}

void corazones_vida(Player *vida)
{
    float mar = 20.0f;
    float tam = 100.0f;
    float sep = 45.0f;

    for (int i = 0; i < VIDA_MAX; i++)
    {
        Texture2D tex = corazon_oscuro;
        if (i < vida->vida)
        {
            tex = corazon_rojo;
        }

        Rectangle ori = {0, 0, (float)tex.width, (float)tex.height};
        Rectangle des = {mar + (i * sep), mar, tam, tam};
        DrawTexturePro(tex, ori, des, Vector2{0, 0}, 0.0f, WHITE);
    }
}

void hud_sangre(Player *j)
{
    DrawText("SANGRE", HUD_X, HUD_Y, 20, WHITE);

    for (int i = 0; i < 3; i++)
    {
        int x = HUD_X + i * (HUD_ANCHO + 8);
        int y = HUD_Y + 28;

        float llen = fminf(fmaxf(j->sangre - i, 0.0F), 1.0F);

        DrawRectangle(x, y, HUD_ANCHO, HUD_ALTO, Fade(BLACK, 0.6F));
        DrawRectangle(x, y, (int)(HUD_ANCHO * llen), HUD_ALTO, RED);
        DrawRectangleLines(x, y, HUD_ANCHO, HUD_ALTO, WHITE);
    }
}

void hud_frasco_murcielago(Player *j)
{
    if (!tienda_tiene(HAB_VOLAR) || frascoMurcTex.id == 0)
    {
        return;
    }

    int totalFrames = 5;
    float anchoFrame = (float)frascoMurcTex.width / totalFrames;
    float altoFrame = (float)frascoMurcTex.height;

    float porcentaje = 1.0F;
    if (j->volar)
    {
        porcentaje = tiempoMurcielago / MURCIELAGO_DURACION;
    }
    else
    {
        if (recargaMurcielago > 0.0F)
        {
            porcentaje = 1.0F - (recargaMurcielago / MURCIELAGO_RECARGA);
        }
    }

    int frame = (int)((1.0F - porcentaje) * (totalFrames - 1));
    if (frame < 0)
    {
        frame = 0;
    }
    if (frame >= totalFrames)
    {
        frame = totalFrames - 1;
    }

    float recorteY = altoFrame * 0.32F;
    float altoUtil = altoFrame * 0.36F;
    Rectangle ori = {frame * anchoFrame, recorteY, anchoFrame, altoUtil};

    float h = 85.0F;
    float w = anchoFrame * (h / altoUtil);
    Rectangle des = {(float)HUD_X, (float)(HUD_Y + 125), w, h};

    DrawTexturePro(frascoMurcTex, ori, des, Vector2{0, 0}, 0.0F, WHITE);
}

void hud_monedas(Player *j)
{
    int y = HUD_Y + 80;
    DrawCircle(HUD_X + 16, y + 16, 16, GOLD);
    DrawText(TextFormat("x %d", j->monedas), HUD_X + 42, y, 32, YELLOW);
}

static const char *formatear_tiempo(float segundos)
{
    int min = (int)(segundos / 60.0F);
    float seg = segundos - (min * 60.0F);
    return TextFormat("%02d:%05.2f", min, seg);
}

void texto_centrado(const char *texto, int y, int tam, Color color)
{
    int anc = MeasureText(texto, tam);
    DrawText(texto, (ANCHO_PANTALLA - anc) / 2, y, tam, color);
}

void hud_correr(Player *j)
{
    hud_sangre(j);
    hud_monedas(j);
    hud_frasco_murcielago(j);
    texto_centrado(TextFormat("TIEMPO: %s", formatear_tiempo(tiempoPartida)), 25, 34, WHITE);
}

static void plataformas_dibujar_una(Rectangle r)
{
    if (platTex.id == 0)
    {
        DrawRectangleRec(r, DARKGRAY);
        return;
    }

    for (float y = 0; y < r.height; y += PLAT_TILE)
    {
        float th = fminf(PLAT_TILE, r.height - y);
        for (float x = 0; x < r.width; x += PLAT_TILE)
        {
            float tw = fminf(PLAT_TILE, r.width - x);
            Rectangle ori = {0, 0, platTex.width * (tw / PLAT_TILE), platTex.height * (th / PLAT_TILE)};
            Rectangle des = {r.x + x, r.y + y, tw, th};
            DrawTexturePro(platTex, ori, des, Vector2{0, 0}, 0.0f, WHITE);
        }
    }
}

static bool plataformas_choca(Player *j)
{
    for (int i = 0; i < numObjetos; i++)
    {
        if (escenario[i].blocking)
        {
            if (CheckCollisionRecs(j->rec, escenario[i].rect))
            {
                return true;
            }
        }
    }
    return false;
}

static void plataformas_poner(Player *j, float x, float y)
{
    j->pos.x = x;
    j->pos.y = y;
    j->rec.x = x;
    j->rec.y = y;
}

static void plataformas_liberar(Player *j)
{
    if (!plataformas_choca(j))
    {
        return;
    }

    float ox = j->pos.x;
    float oy = j->pos.y;

    const float dirs[4][2] = {{0, -1}, {-1, 0}, {1, 0}, {0, 1}};
    for (int d = 0; d < 4; d++)
    {
        for (int pas = 1; pas <= PLAT_ATASCO_MAX; pas++)
        {
            plataformas_poner(j, ox + dirs[d][0] * pas, oy + dirs[d][1] * pas);
            if (!plataformas_choca(j))
            {
                j->velY = 0;
                return;
            }
        }
    }

    plataformas_poner(j, ox, oy);
}

void plataformas_correr(Player *j)
{
    plataformas_liberar(j);
    for (int i = 0; i < numObjetos; i++)
    {
        plataformas_dibujar_una(escenario[i].rect);
    }
}

void actualizar_animacion(Player *j)
{
    int nue;
    if (j->volar)
    {
        nue = FILA_SALTO;
    }
    else
    {
        if (j->saltar != 1)
        {
            nue = FILA_SALTO;
        }
        else
        {
            if (j->velX != 0)
            {
                nue = FILA_CORRER;
            }
            else
            {
                nue = FILA_QUIETO;
            }
        }
    }

    if (nue != fila_anim)
    {
        fila_anim = nue;
        fra = 0;
        tiem = 0;
    }

    if (fila_anim == FILA_SALTO)
    {
        if (j->volar)
        {
            fra = 2;
        }
        else
        {
            if (j->velY < -5)
            {
                fra = 0;
            }
            else
            {
                if (j->velY < -1.5f)
                {
                    fra = 1;
                }
                else
                {
                    if (j->velY < 1.5f)
                    {
                        fra = 2;
                    }
                    else
                    {
                        fra = 3;
                    }
                }
            }
        }
    }
    else
    {
        float pas = 0.25f;
        if (fila_anim == FILA_CORRER)
        {
            pas = 0.10f;
        }

        tiem += GetFrameTime();
        if (tiem >= pas)
        {
            tiem -= pas;
            fra = (fra + 1) % FRAM;
        }
    }
}

void anim_murc()
{
    tmu += GetFrameTime();
    if (tmu >= 0.08f)
    {
        tmu -= 0.08f;
        fmu = (fmu + 1) % FMUR;
    }
}

void dibujar_jugador(Texture2D tex, Player *j, Color tinte)
{
    float anc = tex.width / (float)FRAM;
    float alt = tex.height / (float)FILAS;
    float anO = anc;
    if (j->dir < 0)
    {
        anO = -anc;
    }

    Rectangle ori = {fra * anc, fila_anim * alt, anO, alt};

    float w = anc * ESCALA_SPRITE;
    float h = alt * ESCALA_SPRITE;
    Rectangle des = {j->rec.x + j->rec.width / 2 - w / 2, j->rec.y + j->rec.height - h, w, h};

    DrawTexturePro(tex, ori, des, Vector2{0, 0}, 0.0f, tinte);
}

void dibujar_murc(Texture2D tex, Player *j, Color tinte)
{
    float anc = tex.width / (float)FMUR;
    float alt = (float)tex.height;
    float anO = anc;
    if (j->dir < 0)
    {
        anO = -anc;
    }

    Rectangle ori = {fmu * anc, 0, anO, alt};

    float w = MURW;
    float h = alt * w / anc;
    Rectangle des = {j->rec.x + j->rec.width / 2 - w / 2, j->rec.y + j->rec.height / 2 - h / 2, w, h};

    DrawTexturePro(tex, ori, des, Vector2{0, 0}, 0.0f, tinte);
}

void dibujar_golpe(Player *j)
{
    if (espadaVisible <= 0)
    {
        return;
    }

    if (golpe_text.id == 0)
    {
        DrawRectangleRec(j->arma.rango, j->arma.color);
        return;
    }

    int cua = (int)((1.0F - espadaVisible / GOLPE_DURACION) * GOLPE_CUADROS);
    if (cua < 0)
    {
        cua = 0;
    }
    if (cua > GOLPE_CUADROS - 1)
    {
        cua = GOLPE_CUADROS - 1;
    }

    float anc = golpe_text.width / (float)GOLPE_CUADROS;
    float alt = (float)golpe_text.height;
    float w = anc * GOLPE_ESCALA;
    float h = alt * GOLPE_ESCALA;

    float cen = 4 * GOLPE_ESCALA;
    float cx = j->rec.x + j->rec.width / 2;
    float cy = j->rec.y + 30.0F + j->arma.rango.height / 2;

    float anO = anc;
    float x = cx - cen;
    if (j->dir < 0)
    {
        anO = -anc;
        x = cx - w + cen;
    }

    Rectangle ori = {cua * anc, 0, anO, alt};
    Rectangle des = {x, cy - h / 2, w, h};
    DrawTexturePro(golpe_text, ori, des, Vector2{0, 0}, 0.0f, WHITE);
}

void dibujar_lanza()
{
    if (lanzaDuracion <= 0 || lanza_text.id == 0)
    {
        return;
    }

    int cuadros = 4;
    int cua = ((int)(GetTime() * 16.0F)) % cuadros;

    float anc = lanza_text.width / (float)cuadros;
    float alt = (float)lanza_text.height;

    float recorteY = alt * 0.34F;
    float altoUtil = alt * 0.26F;

    float anO = (lanzaDir < 0) ? -anc : anc;

    float h = 32.0F;
    float w = anc * (h / altoUtil);

    Rectangle ori = {cua * anc, recorteY, anO, altoUtil};
    Rectangle des = {
        lanza.rango.x + lanza.rango.width / 2.0F - w / 2.0F,
        lanza.rango.y + lanza.rango.height / 2.0F - h / 2.0F,
        w, h};

    DrawTexturePro(lanza_text, ori, des, Vector2{0, 0}, 0.0F, WHITE);
}

static void enemigos_dibujar_uno(Enemigo *e, int ind)
{
    int tipo = e->tipo;
    if (tipo < 0 || tipo >= NUM_TIPOS_ENE)
    {
        tipo = 0;
    }
    Texture2D tex = eneTex[tipo];

    if (tex.id == 0)
    {
        DrawRectangleRec(e->base.rec, e->color);
        return;
    }

    float anc = tex.width / (float)eneFrm[tipo];
    float alt = (float)tex.height;

    int cua = ((int)(GetTime() / ENE_PASO) + ind) % eneFrm[tipo];

    float anO = anc;
    if (e->base.dir < 0)
    {
        anO = -anc;
    }
    Rectangle ori = {cua * anc, 0, anO, alt};

    float w = anc * eneEsc[tipo];
    float h = alt * eneEsc[tipo];
    Rectangle des = {e->base.rec.x + e->base.rec.width / 2 - w / 2, e->base.rec.y + e->base.rec.height - h, w, h};

    DrawTexturePro(tex, ori, des, Vector2{0, 0}, 0.0f, WHITE);

#if ENE_VER_CAJA
    DrawRectangleLinesEx(e->base.rec, 2, RED);
#endif
}

void enemigos_dibujar(int pan)
{
    (void)pan;
    for (int i = 0; i < numEnemigos; i++)
    {
        if (lista_enemigos[i].estado)
        {
            enemigos_dibujar_uno(&lista_enemigos[i], i);
        }
    }
}

static bool ir_abj()
{
    if (IsKeyPressed(KEY_DOWN))
    {
        return true;
    }
    return IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
}

static bool ir_arr()
{
    if (IsKeyPressed(KEY_UP))
    {
        return true;
    }
    return IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_UP);
}

static bool ir_ok()
{
    if (IsKeyPressed(KEY_ENTER))
    {
        return true;
    }
    return IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
}

static bool ir_atras()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        return true;
    }
    if (IsKeyPressed(KEY_BACKSPACE))
    {
        return true;
    }
    if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT))
    {
        return true;
    }
    return ir_ok();
}

static int cargar_clasificaciones(float tiempos[], int maxElementos)
{
    FILE *archivo = fopen("clasificaciones.txt", "r");
    if (archivo == NULL)
    {
        return 0;
    }

    float todos[256];
    int total = 0;
    while (total < 256 && fscanf(archivo, "%f", &todos[total]) == 1)
    {
        total++;
    }
    fclose(archivo);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j] > todos[j + 1])
            {
                float aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int cantidad = (total < maxElementos) ? total : maxElementos;
    for (int i = 0; i < cantidad; i++)
    {
        tiempos[i] = todos[i];
    }
    return cantidad;
}

void clasificaciones_actualizar()
{
    if (ir_atras())
    {
        sonido_tocar("seleccion");
        estado = ESTADO_MENU;
    }
}

void clasificaciones_dibujar()
{
    int sw = ANCHO_PANTALLA;
    int sh = LARGO_pantalla;

    fondo1(fondos[0]);
    DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.75F));

    texto_centrado("CLASIFICACIONES", 90, 75, RED);
    texto_centrado("Mejores tiempos en derrotar al Guardian", 185, 32, LIGHTGRAY);

    float mejores[MAX_CLASIFICACIONES];
    int total = cargar_clasificaciones(mejores, MAX_CLASIFICACIONES);

    if (total == 0)
    {
        texto_centrado("Aun no hay tiempos registrados.", sh / 2 - 20, 40, WHITE);
        texto_centrado("Completa el juego para guardar tu record.", sh / 2 + 40, 28, LIGHTGRAY);
    }
    else
    {
        for (int i = 0; i < total; i++)
        {
            int y = 260 + i * 65;
            Color col = WHITE;
            if (i == 0)
            {
                col = RED;
            }
            else if (i == 1)
            {
                col = LIGHTGRAY;
            }
            else if (i == 2)
            {
                col = ORANGE;
            }

            const char *linea = TextFormat("#%d   -   %s", i + 1, formatear_tiempo(mejores[i]));
            texto_centrado(linea, y, 42, col);
        }
    }

    texto_centrado("ESC / ENTER: volver", sh - 80, 24, LIGHTGRAY);
}

void menu_actualizar()
{
    if (ir_abj())
    {
        menuSel = (menuSel + 1) % NUM_OPC;
        sonido_tocar("seleccion");
    }

    if (ir_arr())
    {
        menuSel = (menuSel + NUM_OPC - 1) % NUM_OPC;
        sonido_tocar("seleccion");
    }

    if (ir_ok())
    {
        sonido_tocar("seleccion");
        if (menuSel == OPC_JUGAR)
        {
            estado = ESTADO_JUEGO;
            partidaIniciada = true;
        }
        if (menuSel == OPC_CLASIFICACIONES)
        {
            estado = ESTADO_CLASIFICACIONES;
        }
        if (menuSel == OPC_OPCIONES)
        {
            estado = ESTADO_OPCIONES;
        }
        if (menuSel == OPC_SALIR)
        {
            salir = true;
        }
    }
}

void menu_dibujar()
{
    int sw = ANCHO_PANTALLA;
    int sh = LARGO_pantalla;

    if (fondoMenuTex.id != 0)
    {
        fondo1(fondoMenuTex);
    }
    else
    {
        fondo1(fondos[0]);
    }

    const char *txt[NUM_OPC] = {"Jugar", "Clasificaciones", "Opciones", "Salir"};
    if (partidaIniciada)
    {
        txt[OPC_JUGAR] = "Continuar";
    }

    for (int i = 0; i < NUM_OPC; i++)
    {
        int y = sh / 2 - 40 + i * 85;
        if (i == menuSel)
        {
            texto_centrado(TextFormat("> %s <", txt[i]), y, 50, RED);
        }
        else
        {
            texto_centrado(txt[i], y, 50, RED);
        }
    }

    texto_centrado("ARRIBA/ABAJO: elegir     ENTER: aceptar", sh - 80, 24, LIGHTGRAY);
}

void opciones_actualizar()
{
    if (ir_atras())
    {
        estado = ESTADO_MENU;
    }
}

void opciones_dibujar()
{
    int sw = ANCHO_PANTALLA;
    int sh = LARGO_pantalla;

    fondo1(fondos[0]);
    DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.7F));

    texto_centrado("OPCIONES", 100, 80, RED);
    texto_centrado("Teclado / Mando", 210, 36, LIGHTGRAY);

    const char *lin[] = {
        "Mover: Flechas / Stick izquierdo",
        "Saltar: Z / A",
        "Espada: X / X",
        "Dash: C / B",
        "Lanza de sangre: F / Y",
        "Murcielago: A / Start",
        "Curacion: S / Cruceta abajo",
        "Fortalecimiento: D / Cruceta arriba",
        "Tienda: E / R2 o RT",
        "Pausa: ESC"};
    int tot = sizeof(lin) / sizeof(lin[0]);

    for (int i = 0; i < tot; i++)
    {
        texto_centrado(lin[i], 290 + i * 55, 36, WHITE);
    }

    texto_centrado("ESC / ENTER: volver", sh - 80, 24, LIGHTGRAY);
}

void juego_dibujar()
{
    fondo1(fondos[fondo_inicial]);
    plataformas_correr(&jugador1);
    recompensas_correr(&jugador1, fondo_inicial);

    Color tin = WHITE;
    if (jugador1.invul > 0)
    {
        if ((int)(jugador1.invul * 10) % 2 == 0)
        {
            tin = Fade(WHITE, 0.3F);
        }
    }

    if (jugador1.volar)
    {
        dibujar_murc(texMur, &jugador1, tin);
    }
    else
    {
        dibujar_jugador(texJug, &jugador1, tin);
    }

    enemigos_dibujar(fondo_inicial);
    dibujar_golpe(&jugador1);

    dibujar_lanza();

    if (balaDuracion > 0)
    {
        int cx = (int)(bala.rango.x + bala.rango.width / 2);
        int cy = (int)(bala.rango.y + bala.rango.height / 2);
        DrawCircle(cx, cy, 12, MAROON);
        DrawCircle(cx, cy, 6, RED);
    }

    if (fondo_inicial == 8)
    {
        jefe_dibujar();
    }
    corazones_vida(&jugador1);
    hud_correr(&jugador1);
    tienda_dibujar_icono(&jugador1, fondo_inicial);

    tienda_dibujar_menu(&jugador1);
}

static void enemigo_reiniciar(Enemigo *e, float x, float y, int vida)
{
    e->estado = 1;
    e->base.vida = vida;
    e->base.pos = {x, y};
    e->base.rec.x = x;
    e->base.rec.y = y;
    e->base.velX = 0;
    e->base.velY = 0;
    e->base.invul = 0;
    e->recarga = 1.0F;
}

void partida_reiniciar()
{
    jugador1.pos = {X, Y};
    jugador1.rec = {X, Y, 64.0F, 64.0F};
    jugador1.velX = 0;
    jugador1.velY = 0;
    jugador1.saltar = 1;
    jugador1.vida = VIDA_MAX;
    jugador1.estado = 1;
    jugador1.invul = 0;
    jugador1.volar = false;
    jugador1.sangre = 0;
    jugador1.monedas = 0;
    jugador1.dir = 1;

    for (int i = 0; i < NUM_HAB; i++)
    {
        habilidades[i].comprada = false;
    }
    recompensas_reiniciar();
    jefe_iniciar();

    tiempoPartida = 0.0F;
    dashEspera = 0.0F;
    dashDuracion = 0.0F;
    lanzaDuracion = 0.0F;
    balaDuracion = 0.0F;
    tiempoMurcielago = 0.0F;
    recargaMurcielago = 0.0F;
    fortalecimientoDuracion = 0.0F;

    enemigo_reiniciar(&ene0[0], 320, 812, 15);
    enemigo_reiniciar(&ene0[1], 820, 812, 30);
    enemigo_reiniciar(&ene1[0], 750, 812, 15);
    enemigo_reiniciar(&ene1[1], 1200, 812, 15);
    enemigo_reiniciar(&ene2[0], 800, 812, 15);
    enemigo_reiniciar(&ene2[1], 1350, 812, 25);
    enemigo_reiniciar(&ene3[0], 600, 812, 15);
    enemigo_reiniciar(&ene3[1], 1100, 812, 15);
    enemigo_reiniciar(&ene3[2], 1550, 812, 25);
    enemigo_reiniciar(&ene4[0], 600, 812, 30);
    enemigo_reiniciar(&ene4[1], 1350, 812, 25);
    enemigo_reiniciar(&ene5[0], 880, 812, 15);
    enemigo_reiniciar(&ene5[1], 1120, 812, 30);
    enemigo_reiniciar(&ene5[2], 1830, 812, 25);
    enemigo_reiniciar(&ene6[0], 650, 812, 35);
    enemigo_reiniciar(&ene6[1], 1050, 812, 15);
    enemigo_reiniciar(&ene6[2], 1520, 812, 25);
    enemigo_reiniciar(&ene7[0], 550, 812, 15);
    enemigo_reiniciar(&ene7[1], 1000, 812, 35);
    enemigo_reiniciar(&ene7[2], 1420, 812, 25);

    fondo_inicial = 0;
    cargar(0);
}

void gameover_actualizar()
{
    if (ir_abj() || ir_arr())
    {
        gameOverSel = (gameOverSel + 1) % 2;
        sonido_tocar("seleccion");
    }

    if (ir_ok())
    {
        sonido_tocar("seleccion");
        partida_reiniciar();

        if (gameOverSel == 0)
        {
            estado = ESTADO_JUEGO;
        }
        else
        {
            partidaIniciada = false;
            menuSel = 0;
            estado = ESTADO_MENU;
        }
    }
}

void gameover_dibujar()
{
    int sw = ANCHO_PANTALLA;
    int sh = LARGO_pantalla;

    juego_dibujar();
    DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.75F));

    texto_centrado("GAME OVER", sh / 4, 120, RED);

    const char *txt[2] = {"Reintentar", "Menu Principal"};
    for (int i = 0; i < 2; i++)
    {
        int y = sh / 2 + i * 90;
        if (i == gameOverSel)
        {
            texto_centrado(TextFormat("> %s <", txt[i]), y, 50, RED);
        }
        else
        {
            texto_centrado(txt[i], y, 50, WHITE);
        }
    }

    texto_centrado("ARRIBA/ABAJO: elegir     ENTER: aceptar", sh - 80, 24, LIGHTGRAY);
}

void victoria_actualizar()
{
    if (ir_abj() || ir_arr())
    {
        victoriaSel = (victoriaSel + 1) % 2;
        sonido_tocar("seleccion");
    }

    if (ir_ok())
    {
        sonido_tocar("seleccion");
        partida_reiniciar();

        if (victoriaSel == 0)
        {
            estado = ESTADO_JUEGO;
        }
        else
        {
            partidaIniciada = false;
            menuSel = 0;
            estado = ESTADO_MENU;
        }
    }
}

void victoria_dibujar()
{
    int sw = ANCHO_PANTALLA;
    int sh = LARGO_pantalla;

    juego_dibujar();
    DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.75F));

    texto_centrado("VICTORIA", sh / 4 - 40, 120, RED);
    texto_centrado("Derrotaste al Guardian del Abismo", sh / 4 + 95, 40, WHITE);
    texto_centrado(TextFormat("Tiempo final: %s", formatear_tiempo(tiempoPartida)), sh / 4 + 150, 38, YELLOW);

    const char *txt[2] = {"Jugar de nuevo", "Menu Principal"};
    for (int i = 0; i < 2; i++)
    {
        int y = sh / 2 + i * 90;
        if (i == victoriaSel)
        {
            texto_centrado(TextFormat("> %s <", txt[i]), y, 50, RED);
        }
        else
        {
            texto_centrado(txt[i], y, 50, WHITE);
        }
    }

    texto_centrado("ARRIBA/ABAJO: elegir     ENTER: aceptar", sh - 80, 24, LIGHTGRAY);
}