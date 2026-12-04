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
#define MONEDAS_GOLPE 2   // ALV
#define MONEDAS_MATAR 15  // ALV
#define SANGRE_GOLPE 0.5F // ALV
#define VEL_BALA 6
#define BALA_DURACION 3
#define DISPARO_ESPERA 2.0F
#define DISPARO_RANGO 900
// ====================== CONFIGURACION DEL JEFE ======================
#define JEFE_VIDA_MAX 120
#define JEFE_ANCHO 110.0F
#define JEFE_ALTO 130.0F
#define JEFE_PISO_Y 716.0F // Altura superior de la plataforma principal de esc3

// Estados del ciclo en bucle (coinciden con las 4 filas del sprite sheet 4x4)
enum
{
    JEFE_SALTO = 0,       // Fila 0: Salto de un lado a otro
    JEFE_GOLPE_PISO = 1,  // Fila 1: Golpe con espada al piso -> ondas expansivas
    JEFE_RAYOS_CIELO = 2, // Fila 2: Corte lateral -> rayos caen del cielo
    JEFE_DESCANSO = 3     // Fila 3: Arrodillado cansado (unico momento vulnerable)
};

// Duracion en segundos de cada fase del bucle
#define TIEMPO_SALTO 2.2F
#define TIEMPO_GOLPE_PISO 3.0F
#define TIEMPO_RAYOS_CIELO 3.5F
#define TIEMPO_DESCANSO 4.0F

// Proyectiles morados del jefe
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
    float aviso;    // Tiempo de advertencia antes de que caiga el rayo
    float descarga; // Tiempo que el rayo hace dano
    bool activo;
} RayoCielo;

typedef struct
{
    Rectangle caja;
    int vida;
    bool vivo;
    int mirada; // 1 = derecha, -1 = izquierda

    int estado;
    float tiempoEstado;
    int filaAnim;
    int cuadroAnim;
    float tiempoAnim;
    float invul; // Parpadeo al recibir dano

    // Variables de movimiento para el salto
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
    int monedas; // yolopusealvaro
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

    int dispara; // ALV
    float recarga;
} _enemigo;

// jugador
// pos, rec, velX, velY, saltar, eje, tipo (1 = espada), arma, dir, vida, estado, invul, volar, sangre, monedas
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

// ataque de contacto de los enemigos
Armas contacto = {-1, {X, Y, 48.0F, 48.0F}, RED, 1, 0.0F};

// armas: tipo, rango, color, dano, tiempo entre ataques (seg)
Armas espada = {1, {X, Y, 90.0F, 48.0F}, RED, 5, 0.4F};
Armas lanza = {4, {X, Y, 32.0F, 16.0F}, BLUE, 8, 1.0F};
Armas bala = {5, {X, Y, 24.0F, 12.0F}, MAROON, 1, 0.0F};

// pantalla 0
Objeto esc0[] = {
    {{0, 700, 2160, 200}, 1, BLACK}, // suelo
    {{0, 400, 200, 200}, 1, BLUE},   // pared izquierda
    // subida
    {{1040, 640, 160, 60}, 1, RED},
    {{1200, 580, 160, 120}, 1, RED},
    {{1360, 520, 160, 180}, 1, RED},
    {{1540, 460, 200, 30}, 1, RED}, // plataforma alta
    // bajada (regreso)
    {{1760, 520, 110, 30}, 1, RED},
    {{1850, 580, 50, 30}, 1, RED},
    // solo murcielago
    {{1000, 260, 220, 30}, 1, RED}};

Enemigo ene0[] = {
    {{{800, 652}, {800, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 20}, 1, WHITE, 150.0F, 0.0F, 1.5F, contacto},
    {{{300, 652}, {300, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, GREEN, 200.0F, 0.0F, 2.0F, contacto}};

// pantalla 1
Objeto esc1[] = {
    {{0, 700, 2160, 200}, 1, BLACK},
    // subida
    {{200, 640, 150, 60}, 1, BLUE},
    {{350, 580, 150, 120}, 1, BLUE},
    {{500, 520, 150, 180}, 1, BLUE},
    {{680, 460, 120, 30}, 1, BLUE}, // plataforma alta
    // bajada (regreso)
    {{830, 520, 110, 30}, 1, BLUE},
    {{970, 580, 110, 30}, 1, BLUE},
    // solo murcielago
    {{1150, 260, 220, 30}, 1, BLUE}};

Enemigo ene1[] = {
    {{{900, 652}, {900, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 10}, 1, WHITE, 150.0F, 0.0F, 2.0F, contacto}};

// pantalla 2
Objeto esc2[] = {
    {{0, 700, 2160, 200}, 1, BLACK},
    // subida
    {{250, 640, 150, 60}, 1, BLUE},
    {{400, 580, 150, 120}, 1, BLUE},
    {{550, 520, 150, 180}, 1, BLUE},
    {{750, 460, 160, 30}, 1, BLUE},
    {{960, 400, 160, 30}, 1, BLUE}, // plataforma alta
    // bajada (regreso)
    {{1150, 460, 120, 30}, 1, BLUE},
    {{1300, 520, 120, 30}, 1, BLUE},
    {{1450, 580, 120, 30}, 1, BLUE},
    // solo murcielago
    {{1500, 200, 220, 30}, 1, BLUE}};

Enemigo ene2[] = {
    {{{1000, 652}, {1000, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 30}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F}};

// pantalla final
Objeto esc3[] = {
    {{0, 700, 2160, 200}, 1, BLACK},
};

Enemigo ene3[] = {
    {{{1000, 652}, {1000, 652, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 30}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F}};

// los que usa el juego (cambian con cargar())
Objeto *escenario = esc0;
int numObjetos = sizeof(esc0) / sizeof(esc0[0]);
Enemigo *lista_enemigos = ene0;
int numEnemigos = sizeof(ene0) / sizeof(ene0[0]);