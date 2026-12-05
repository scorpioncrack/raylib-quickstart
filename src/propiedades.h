#pragma once
#include "raylib.h"
#include "sonido.h"
#include "resource_dir.h"
#define X 510
#define Y 400
#define SPEED 5
#define SALTO 10
#define GRAVEDAD 0.4F
#define IFRAME 1.0F
#define FRAM 4
#define DASH SPEED * 2.5
#define DASH_DURACION 0.15F
#define DASH_ESPERA 2
#define VEL_LANZA 5
#define LANZA_DURACION 5
#define FORT_DURACION 15.0F
#define FUERZA 1.25F
#define SANGRE_MAX 3.0F
#define VIDA_MAX 5
#define COSTO_CURAR 2.0F
#define CURA_VIDA 3
#define MONEDAS_GOLPE 2
#define MONEDAS_MATAR 15
#define SANGRE_GOLPE 0.5F
#define VEL_BALA 6
#define BALA_DURACION 3
#define DISPARO_ESPERA 2.0F
#define DISPARO_RANGO 900
#define JEFE_VIDA_MAX 120
#define JEFE_ANCHO 110.0F
#define JEFE_ALTO 130.0F
#define JEFE_PISO_Y 716.0F

enum
{
    JEFE_SALTO = 0,
    JEFE_GOLPE_PISO = 1,
    JEFE_RAYOS_CIELO = 2,
    JEFE_DESCANSO = 3
};

#define TIEMPO_SALTO 2.2F
#define TIEMPO_GOLPE_PISO 3.0F
#define TIEMPO_RAYOS_CIELO 3.5F
#define TIEMPO_DESCANSO 4.0F

#define MAX_ONDAS_PISO 2
#define MAX_RAYOS_CIELO 6

typedef struct
{
    Rectangle caja;
    float velX;
    bool activa;
} OndaPiso;

typedef struct
{
    Rectangle caja;
    float aviso;
    float descarga;
    bool activo;
} RayoCielo;

typedef struct
{
    Rectangle caja;
    int vida;
    bool vivo;
    int mirada;

    int estado;
    float tiempoEstado;
    int filaAnim;
    int cuadroAnim;
    float tiempoAnim;
    float invul;

    float saltoInicioX;
    float saltoMetaX;
    bool ataqueHecho;
} JefeFinal;

JefeFinal jefe;
OndaPiso ondasPiso[MAX_ONDAS_PISO];
RayoCielo rayosCielo[MAX_RAYOS_CIELO];
Texture2D texJefe;
Texture2D texOndaPiso;

typedef struct Armas
{
    int tipo;
    Rectangle rango;
    Color color;
    int dano;
    float tiempo;
} _armas;

typedef struct Player
{
    Vector2 pos;
    Rectangle rec;
    float velX;
    float velY;
    int saltar;
    int eje;
    int tipo;
    Armas arma;
    int dir;
    int vida;
    int estado;
    float invul;
    bool volar;
    float sangre;
    int monedas;
} _player;

typedef struct Objeto
{
    Rectangle rect;
    int blocking;
    Color color;
} _objeto;

typedef struct Enemigo
{
    Player base;
    int estado;
    Color color;
    float distancia;
    float desplazado;
    float velocidad;
    Armas ataque;

    int dispara;
    float recarga;
} _enemigo;

Player jugador1 = {
    {X, Y},
    {X, Y, 64.0F, 64.0F},
    0,
    0,
    1,
    0,
    1,
    {},
    1,
    5,
    1,
    0,
    false,
    0,
    0};

Armas contacto = {-1, {X, Y, 48.0F, 48.0F}, RED, 1, 0.0F};

Armas espada = {1, {X, Y, 90.0F, 48.0F}, RED, 5, 0.4F};
Armas lanza = {4, {X, Y, 32.0F, 16.0F}, BLUE, 8, 1.0F};
Armas bala = {5, {X, Y, 24.0F, 12.0F}, MAROON, 1, 0.0F};

Objeto esc0[] = {
    {{0, 700, 2160, 200}, 1, BLACK},
    {{0, 400, 200, 200}, 1, BLUE},
    {{1040, 640, 160, 60}, 1, RED},
    {{1200, 580, 160, 120}, 1, RED},
    {{1360, 520, 160, 180}, 1, RED},
    {{1540, 460, 200, 30}, 1, RED},
    {{1760, 520, 110, 30}, 1, RED},
    {{1850, 580, 50, 30}, 1, RED},
    {{1000, 260, 220, 30}, 1, RED}};

Enemigo ene0[] = {
    {{{800, 652}, {800, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 20}, 1, WHITE, 150.0F, 0.0F, 1.5F, contacto},
    {{{300, 652}, {300, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, GREEN, 200.0F, 0.0F, 2.0F, contacto}};

Objeto esc1[] = {
    {{0, 700, 2160, 200}, 1, BLACK},
    {{200, 640, 150, 60}, 1, BLUE},
    {{350, 580, 150, 120}, 1, BLUE},
    {{500, 520, 150, 180}, 1, BLUE},
    {{680, 460, 120, 30}, 1, BLUE},
    {{830, 520, 110, 30}, 1, BLUE},
    {{970, 580, 110, 30}, 1, BLUE},
    {{1150, 260, 220, 30}, 1, BLUE}};

Enemigo ene1[] = {
    {{{900, 652}, {900, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 10}, 1, WHITE, 150.0F, 0.0F, 2.0F, contacto}};

Objeto esc2[] = {
    {{0, 700, 2160, 200}, 1, BLACK},
    {{250, 640, 150, 60}, 1, BLUE},
    {{400, 580, 150, 120}, 1, BLUE},
    {{550, 520, 150, 180}, 1, BLUE},
    {{750, 460, 160, 30}, 1, BLUE},
    {{960, 400, 160, 30}, 1, BLUE},
    {{1150, 460, 120, 30}, 1, BLUE},
    {{1300, 520, 120, 30}, 1, BLUE},
    {{1450, 580, 120, 30}, 1, BLUE},
    {{1500, 200, 220, 30}, 1, BLUE}};

Enemigo ene2[] = {
    {{{1000, 652}, {1000, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 30}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F}};

Objeto esc3[] = {
    {{0, 700, 2160, 200}, 1, BLACK},
};

Enemigo ene3[] = {
    {{{1000, 652}, {1000, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 30}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F}};

Objeto *escenario = esc0;
int numObjetos = sizeof(esc0) / sizeof(esc0[0]);
Enemigo *lista_enemigos = ene0;
int numEnemigos = sizeof(ene0) / sizeof(ene0[0]);