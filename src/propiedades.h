#pragma once
#include "raylib.h"
#include "sonido.h"
#include "resource_dir.h"
#define X 510
#define Y 560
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
#define JEFE_PISO_Y 876.0F

enum
{
    JEFE_SALTO = 0,
    JEFE_GOLPE_PISO = 1,
    JEFE_RAYOS_CIELO = 2,
    JEFE_DESCANSO = 3
};

enum
{
    ENE_ESQUELETO = 0,
    ENE_MURCIELAGO = 1,
    ENE_CAZADOR = 2,
    NUM_TIPOS_ENE = 3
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
    int tipo;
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

// --- ZONA 1 (0): Entrada (Murcielago Oscuro + Guardian Esqueleto) ---
Objeto esc0[] = {
    {{0, 860, 2160, 240}, 1, BLACK},
    {{0, 560, 200, 200}, 1, BLUE},
    {{1040, 800, 160, 60}, 1, RED},
    {{1200, 740, 160, 120}, 1, RED},
    {{1360, 680, 160, 180}, 1, RED},
    {{1540, 620, 200, 30}, 1, RED},
    {{1760, 680, 110, 30}, 1, RED},
    {{1850, 740, 50, 30}, 1, RED},
    {{1000, 420, 220, 30}, 1, RED}};

Enemigo ene0[] = {
    {{{320, 812}, {320, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, GREEN, 200.0F, 0.0F, 2.2F, contacto, 0, 0.0F, ENE_MURCIELAGO},
    {{{820, 812}, {820, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 30}, 1, WHITE, 150.0F, 0.0F, 1.6F, contacto, 0, 0.0F, ENE_ESQUELETO}};

// --- ZONA 2 (1): Ruinas escalonadas (Murcielagos Oscuros) ---
Objeto esc1[] = {
    {{0, 860, 2160, 240}, 1, BLACK},
    {{200, 800, 150, 60}, 1, BLUE},
    {{350, 740, 150, 120}, 1, BLUE},
    {{500, 680, 150, 180}, 1, BLUE},
    {{680, 620, 120, 30}, 1, BLUE},
    {{830, 680, 110, 30}, 1, BLUE},
    {{970, 740, 110, 30}, 1, BLUE},
    {{1150, 420, 220, 30}, 1, BLUE}};

Enemigo ene1[] = {
    {{{750, 812}, {750, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, WHITE, 150.0F, 0.0F, 2.1F, contacto, 0, 0.0F, ENE_MURCIELAGO},
    {{{1200, 812}, {1200, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, GREEN, 180.0F, 0.0F, 2.3F, contacto, 0, 0.0F, ENE_MURCIELAGO}};

// --- ZONA 3 (2): Puente alto (Murcielago Oscuro + Cazador Oscuro) ---
Objeto esc2[] = {
    {{0, 860, 2160, 240}, 1, BLACK},
    {{250, 800, 150, 60}, 1, BLUE},
    {{400, 740, 150, 120}, 1, BLUE},
    {{550, 680, 150, 180}, 1, BLUE},
    {{750, 620, 160, 30}, 1, BLUE},
    {{960, 560, 160, 30}, 1, BLUE},
    {{1150, 620, 120, 30}, 1, BLUE},
    {{1300, 680, 120, 30}, 1, BLUE},
    {{1450, 740, 120, 30}, 1, BLUE},
    {{1500, 360, 220, 30}, 1, BLUE}};

Enemigo ene2[] = {
    {{{800, 812}, {800, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, WHITE, 160.0F, 0.0F, 2.2F, contacto, 0, 0.0F, ENE_MURCIELAGO},
    {{{1350, 812}, {1350, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 25}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F, ENE_CAZADOR}};

// --- ZONA 4 (3): Caverna de columnas (Murcielagos Oscuros + Cazador Oscuro) ---
Objeto esc3[] = {
    {{0, 860, 2160, 240}, 1, BLACK},
    {{300, 770, 140, 90}, 1, RED},
    {{520, 690, 160, 30}, 1, RED},
    {{780, 610, 160, 30}, 1, RED},
    {{1040, 690, 160, 30}, 1, RED},
    {{1300, 770, 140, 90}, 1, RED},
    {{750, 400, 220, 30}, 1, RED}};

Enemigo ene3[] = {
    {{{600, 812}, {600, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, WHITE, 180.0F, 0.0F, 2.3F, contacto, 0, 0.0F, ENE_MURCIELAGO},
    {{{1100, 812}, {1100, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, GREEN, 180.0F, 0.0F, 2.4F, contacto, 0, 0.0F, ENE_MURCIELAGO},
    {{{1550, 812}, {1550, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 25}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F, ENE_CAZADOR}};

// --- ZONA 5 (4): Pasarela suspendida (Guardian Esqueleto + Cazador Oscuro) ---
Objeto esc4[] = {
    {{0, 860, 2160, 240}, 1, BLACK},
    {{220, 780, 130, 80}, 1, BLUE},
    {{420, 700, 180, 30}, 1, BLUE},
    {{680, 620, 180, 30}, 1, BLUE},
    {{940, 540, 220, 30}, 1, BLUE},
    {{1240, 620, 180, 30}, 1, BLUE},
    {{1500, 700, 180, 30}, 1, BLUE},
    {{940, 350, 220, 30}, 1, BLUE}};

Enemigo ene4[] = {
    {{{600, 812}, {600, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 30}, 1, WHITE, 200.0F, 0.0F, 1.7F, contacto, 0, 0.0F, ENE_ESQUELETO},
    {{{1350, 812}, {1350, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 25}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F, ENE_CAZADOR}};

// --- ZONA 6 (5): Valle de los pilares (Murcielago + Guardian Esqueleto + Cazador) ---
Objeto esc5[] = {
    {{0, 860, 2160, 240}, 1, BLACK},
    {{280, 790, 150, 70}, 1, RED},
    {{480, 720, 150, 140}, 1, RED},
    {{680, 650, 150, 210}, 1, RED},
    {{920, 590, 240, 30}, 1, RED},
    {{1240, 650, 150, 210}, 1, RED},
    {{1440, 720, 150, 140}, 1, RED},
    {{1640, 790, 150, 70}, 1, RED},
    {{930, 380, 220, 30}, 1, RED}};

Enemigo ene5[] = {
    {{{880, 812}, {880, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, GREEN, 220.0F, 0.0F, 2.4F, contacto, 0, 0.0F, ENE_MURCIELAGO},
    {{{1120, 812}, {1120, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 30}, 1, WHITE, 220.0F, 0.0F, 1.8F, contacto, 0, 0.0F, ENE_ESQUELETO},
    {{{1830, 812}, {1830, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 25}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F, ENE_CAZADOR}};

// --- ZONA 7 (6): Galeria subterranea (Guardian Esqueleto + Murcielago + Cazador) ---
Objeto esc6[] = {
    {{0, 860, 2160, 240}, 1, BLACK},
    {{260, 720, 200, 30}, 1, BLUE},
    {{560, 620, 220, 30}, 1, BLUE},
    {{880, 520, 220, 30}, 1, BLUE},
    {{1200, 620, 220, 30}, 1, BLUE},
    {{1500, 720, 200, 30}, 1, BLUE},
    {{880, 340, 220, 30}, 1, BLUE}};

Enemigo ene6[] = {
    {{{650, 812}, {650, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 35}, 1, WHITE, 200.0F, 0.0F, 1.8F, contacto, 0, 0.0F, ENE_ESQUELETO},
    {{{1050, 812}, {1050, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, GREEN, 220.0F, 0.0F, 2.5F, contacto, 0, 0.0F, ENE_MURCIELAGO},
    {{{1520, 812}, {1520, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 25}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F, ENE_CAZADOR}};

// --- ZONA 8 (7): Antesala del Abismo (Murcielago + Guardian Esqueleto + Cazador) ---
Objeto esc7[] = {
    {{0, 860, 2160, 240}, 1, BLACK},
    {{240, 780, 160, 80}, 1, RED},
    {{460, 690, 180, 30}, 1, RED},
    {{720, 600, 200, 30}, 1, RED},
    {{1020, 600, 200, 30}, 1, RED},
    {{1300, 690, 180, 30}, 1, RED},
    {{1540, 780, 160, 80}, 1, RED},
    {{860, 390, 240, 30}, 1, RED}};

Enemigo ene7[] = {
    {{{550, 812}, {550, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 15}, 1, GREEN, 220.0F, 0.0F, 2.5F, contacto, 0, 0.0F, ENE_MURCIELAGO},
    {{{1000, 812}, {1000, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 35}, 1, WHITE, 220.0F, 0.0F, 1.8F, contacto, 0, 0.0F, ENE_ESQUELETO},
    {{{1420, 812}, {1420, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 25}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F, ENE_CAZADOR}};

// --- ZONA 9 (8): Arena del Jefe Final ---
Objeto esc8[] = {
    {{0, 860, 2160, 240}, 1, BLACK}};

Enemigo ene8[] = {
    {{{1000, 812}, {1000, 812, 48.0F, 48.0F}, 0, 0, 0, 0, 0, {}, 1, 25}, 1, PURPLE, 0.0F, 0.0F, 0.0F, contacto, 1, 1.0F, ENE_CAZADOR}};

Objeto *escenario = esc0;
int numObjetos = sizeof(esc0) / sizeof(esc0[0]);
Enemigo *lista_enemigos = ene0;
int numEnemigos = sizeof(ene0) / sizeof(ene0[0]);