#pragma once
#include "raylib.h"

// volumen general (0.0 a 1.0): sube o baja TODA la música / TODOS los efectos
#define VOL_MUSICA 0.5F
#define VOL_SONIDOS 1.0F

typedef struct Sonido
{
    const char *nombre;  // nombre corto que usas en el juego
    const char *archivo; // ruta dentro de resources
    int esMusica;        // 1 = música, 0 = efecto
    float volumen;       // volumen propio de ese sonido (se multiplica por el general)
    int bucle;           // solo música: 1 = en loop, 0 = suena una vez
    Music musica;
    Sound efecto;
    int cargado; // 1 si el archivo existía y se cargó
} _sonido;

// ====================== CATALOGO ======================
// Para agregar un sonido: copia una línea y cambia nombre y archivo.
// Los volúmenes ya están balanceados según lo que suena cada audio.
Sonido catalogo[] = {
    // nombre       archivo                   esMusica volumen bucle
    {"menu",        "musica/menu.mp3",        1, 1.0F, 1, {}, {}, 0},
    {"cueva",       "musica/cueva.mp3",       1, 0.5F, 1, {}, {}, 0}, // suena más fuerte que menu, por eso 0.5
    {"saltar",      "sfx/saltar.wav",         0, 0.5F, 0, {}, {}, 0}, // se repite mucho: bajito
    {"espada",      "sfx/espada.wav",         0, 0.9F, 0, {}, {}, 0},
    {"lanza",       "sfx/lanza.wav",          0, 0.9F, 0, {}, {}, 0},
    {"perder",      "sfx/perder.wav",         0, 0.8F, 0, {}, {}, 0},
    {"seleccion",   "sfx/seleccion.wav",      0, 0.7F, 0, {}, {}, 0},
    {"golpe",       "sfx/golpe.wav",          0, 0.9F, 0, {}, {}, 0}, // le pegas a un enemigo
    {"dano",        "sfx/dano.wav",           0, 0.6F, 0, {}, {}, 0}}; // te pegan a ti (el original era más fuerte)
int numSonidos = sizeof(catalogo) / sizeof(catalogo[0]);
int musicaActual = -1; // índice de la música que suena, -1 = ninguna

// ====================== FUNCIONES ======================

int sonido_buscar(const char *nombre)
{
    for (int i = 0; i < numSonidos; i++)
    {
        if (TextIsEqual(catalogo[i].nombre, nombre))
            return i;
    }
    return -1;
}

// después de InitWindow y SearchAndSetResourceDir
void sonido_iniciar()
{
    InitAudioDevice();
    if (IsAudioDeviceReady() == false)
        return;

    for (int i = 0; i < numSonidos; i++)
    {
        if (FileExists(catalogo[i].archivo))
        {
            if (catalogo[i].esMusica == 1)
            {
                catalogo[i].musica = LoadMusicStream(catalogo[i].archivo);
                catalogo[i].musica.looping = (catalogo[i].bucle == 1);
                SetMusicVolume(catalogo[i].musica, catalogo[i].volumen * VOL_MUSICA);
            }
            else
            {
                catalogo[i].efecto = LoadSound(catalogo[i].archivo);
                SetSoundVolume(catalogo[i].efecto, catalogo[i].volumen * VOL_SONIDOS);
            }
            catalogo[i].cargado = 1;
        }
        else
            TraceLog(LOG_WARNING, "SONIDO: no existe %s (se ignora)", catalogo[i].archivo);
    }
}

// una vez por frame, dentro del while
void sonido_actualizar()
{
    if (musicaActual >= 0)
        UpdateMusicStream(catalogo[musicaActual].musica);
}

// antes de CloseWindow
void sonido_cerrar()
{
    for (int i = 0; i < numSonidos; i++)
    {
        if (catalogo[i].cargado == 1)
        {
            if (catalogo[i].esMusica == 1)
                UnloadMusicStream(catalogo[i].musica);
            else
                UnloadSound(catalogo[i].efecto);
        }
    }
    CloseAudioDevice();
}

// Toca la música. Si ya suena esa, no hace nada (se puede llamar cada frame)
void musica_tocar(const char *nombre)
{
    int i = sonido_buscar(nombre);
    if (i < 0)
        return;
    if (i == musicaActual)
        return;
    if (catalogo[i].cargado == 0)
        return;
    if (catalogo[i].esMusica == 0)
        return;

    if (musicaActual >= 0)
        StopMusicStream(catalogo[musicaActual].musica);
    musicaActual = i;
    PlayMusicStream(catalogo[i].musica);
}

void musica_parar()
{
    if (musicaActual >= 0)
        StopMusicStream(catalogo[musicaActual].musica);
    musicaActual = -1;
}

// Toca un efecto una vez
void sonido_tocar(const char *nombre)
{
    int i = sonido_buscar(nombre);
    if (i < 0)
        return;
    if (catalogo[i].cargado == 0)
        return;
    if (catalogo[i].esMusica == 1)
        return;
    PlaySound(catalogo[i].efecto);
}