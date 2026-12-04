// JESUS GMALIEL AVILEZ SUAREZ
#pragma once
#include "propiedades.h"
#include "mas.h" // libreria de la tienda (HAB_VOLAR, HAB_DASH, HAB_SANGRE, tienda_tiene)
#include <cmath> // fabsf
#define NUM_FONDOS 4
#define ANCHO_PANTALLA 1920
#define LARGO_pantalla 1080

Texture2D fondos[NUM_FONDOS];
int fondo_inicial = 0;

Objeto areas[2];

// variables del jugador que usan act_jug y el dibujado del main

float timer = 100.0F, espadaVisible = 0.0F, dashEspera = 0.0F, dashDuracion = 0.0F, lanzaDuracion = 0.0F;
float tiempoMurcielago = 0.0F;
const float MURCIELAGO_DURACION = 8.0F; // Segundos que dura convertido en murcielago
float recargaMurcielago = 0.0F;
const float MURCIELAGO_RECARGA = 10.0F; // Segundos que tarda en volver a usarse
float fortalecimientoDuracion = 0.0F;
float danoExtra = 1.0F;
int lanzaDir = 1; // direccion en la que va la lanza (se fija al lanzarla)
float balaDuracion = 0.0F;
int balaDir = 1;
float tiem = 0.0F;
int fra = 0;
int fila_anim = 0; // 0 quieto, 1 correr, 2 saltar

// actualizar
void act_jug(Player *entidad);
void pantallas();
// movimiento y colisiones
void movimiento(Player *entidad);
void objetos(Player *entidad);
void plataforma(Player *entidad, Objeto *plataforma);
void dash(Player *entidad);
// habilidades
void lanza_sangre();
void curar(Player *entidad);
// combate
void ataque(Player *jugador);
void impacto(Player *jugador, Enemigo *enemigo);
void enemigo_ataque(Player &jugador);
// enemigos
void enemigos(Player jugador);
void patrulla();

void cazador(Enemigo *enemigo);
void bala_enemiga(Player *jugador);

// ==================== ACTUALIZAR ====================

void act_jug(Player *entidad)
{
    // timers
    timer += GetFrameTime();
    espadaVisible -= GetFrameTime();
    entidad->invul -= GetFrameTime();
    dashEspera -= GetFrameTime();
    dashDuracion -= GetFrameTime();
    lanzaDuracion -= GetFrameTime();
    fortalecimientoDuracion -= GetFrameTime();
    balaDuracion -= GetFrameTime();

    // entradas del control (la animacion la maneja actualizar_animacion)
    float ejeX = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
    float ejeY = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y);

    // movimiento del jugador
    entidad->velX = 0;
    if (entidad->volar)
    {
        entidad->velY = 0;
        if (ejeY > 0.3F || IsKeyDown(KEY_DOWN))
            entidad->velY = SPEED;

        if (ejeY < -0.3F || IsKeyDown(KEY_UP))
            entidad->velY = -SPEED;
    }
    else
    {
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) || IsKeyPressed(KEY_Z))
        {
            if (entidad->saltar == 1)
            {
                entidad->saltar = 0;
                entidad->velY = -SALTO;
                sonido_tocar("saltar"); // NUEVO
            }
        }
    }

    // activar / desactivar vuelo (bloqueado hasta comprarlo en la tienda)
    // activar / desactivar vuelo con limite de tiempo
    if (tienda_tiene(HAB_VOLAR))
    {
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT) || IsKeyPressed(KEY_A))
        {
            if (!entidad->volar && recargaMurcielago <= 0.0F)
            {
                entidad->volar = true;
                tiempoMurcielago = MURCIELAGO_DURACION;
                entidad->pos.y += 24;
                entidad->rec.height = 40;
                entidad->rec.y = entidad->pos.y;
            }
            else if (entidad->volar) // Si cancela manualmente, inicia los 10s de recarga
            {
                entidad->volar = false;
                tiempoMurcielago = 0.0F;
                recargaMurcielago = MURCIELAGO_RECARGA;
                entidad->pos.y -= 24;
                entidad->rec.height = 64;
                entidad->rec.y = entidad->pos.y;
            }
        }
    }

    // controlar tiempo de vuelo y tiempo de recarga
    if (entidad->volar)
    {
        tiempoMurcielago -= GetFrameTime();
        if (tiempoMurcielago <= 0.0F)
        {
            tiempoMurcielago = 0.0F;
            entidad->volar = false;
            recargaMurcielago = MURCIELAGO_RECARGA; // Empiezan los 10 seg de espera
            entidad->pos.y -= 24;
            entidad->rec.height = 64;
            entidad->rec.y = entidad->pos.y;
        }
    }
    else if (recargaMurcielago > 0.0F)
    {
        recargaMurcielago -= GetFrameTime();
        if (recargaMurcielago < 0.0F)
            recargaMurcielago = 0.0F;
    }

    if (ejeX < -0.3F || IsKeyDown(KEY_LEFT))
        entidad->velX = -SPEED;
    if (ejeX > 0.3F || IsKeyDown(KEY_RIGHT))
        entidad->velX = SPEED;

    if (entidad->velX != 0)
        entidad->dir = (entidad->velX > 0) ? 1 : -1;

    // habilidades: dash (bloqueado hasta comprarlo)
    if (tienda_tiene(HAB_DASH))
    {
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT) || IsKeyPressed(KEY_C))
        {
            if (dashEspera < 0)
            {
                dashEspera = DASH_ESPERA;
                dashDuracion = DASH_DURACION;
            }
        }
    }
    if (dashDuracion > 0)
    {
        dash(entidad);
    }

    // habilidades: lanza de sangre (bloqueada hasta comprarla)
    if (tienda_tiene(HAB_SANGRE))
    {
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_UP) || IsKeyPressed(KEY_F))
        {
            if (entidad->sangre >= 1 && lanzaDuracion <= 0)
            {
                entidad->sangre -= 1.0F;
                lanzaDuracion = LANZA_DURACION;
                lanzaDir = entidad->dir;
                sonido_tocar("lanza");

                if (lanzaDir == 1)
                    lanza.rango.x = entidad->pos.x + entidad->rec.width;
                else
                    lanza.rango.x = entidad->pos.x - lanza.rango.width;
                lanza.rango.y = entidad->pos.y + 30.0F;
            }
        }
    }
    if (lanzaDuracion > 0)
    {
        lanza_sangre();
    }

    // habiliades: curacion
    if (tienda_tiene(HAB_CURAR))
    {
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN) || IsKeyPressed(KEY_S))
        {
            if (entidad->sangre >= COSTO_CURAR && entidad->vida < VIDA_MAX)
                curar(entidad);
        }
    }

    // habilidades: fortaleciiento(bloqueada hasta comprarla)
    if (tienda_tiene(HAB_FUERZA))
    {
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_UP) || IsKeyPressed(KEY_D))
        {
            if (entidad->sangre >= 1)
            {
                if (fortalecimientoDuracion <= 0)
                {

                    entidad->sangre -= 1.0F;
                    fortalecimientoDuracion = FORT_DURACION;
                }
            }
        }
    }

    if (fortalecimientoDuracion > 0)
    {
        danoExtra = FUERZA;
    }
    else
    {
        danoExtra = 1.0F;
    }

    // ataque del jugador
    if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_LEFT) || IsKeyPressed(KEY_X))
    {
        if (timer >= entidad->arma.tiempo)
        {
            ataque(entidad);
            timer = 0.0F;
            espadaVisible = 0.15F;
            sonido_tocar("espada"); // NUEVO
        }
    }
    if (balaDuracion > 0)
    {
        bala_enemiga(entidad);
    }

    // dano de enemigos y movimiento
    enemigo_ataque(*entidad);
    movimiento(entidad);
    patrulla();
}

// ==================== MOVIMIENTO Y COLISIONES ====================
void movimiento(Player *entidad)
{
    // movimiento en x
    entidad->pos.x += entidad->velX;
    entidad->rec.x = entidad->pos.x;
    entidad->eje = 1;
    objetos(entidad);

    // movimiento en y
    if (!entidad->volar)
    {
        entidad->velY += GRAVEDAD;
    }

    entidad->pos.y += entidad->velY;
    entidad->rec.y = entidad->pos.y;
    entidad->eje = 0;
    entidad->saltar = 0;
    objetos(entidad);
}

// objetos con colisiones
void objetos(Player *entidad)
{
    for (int i = 0; i < numObjetos; i++)
        plataforma(entidad, &escenario[i]);
}

void plataforma(Player *entidad, Objeto *plataforma)
{
    float dir;
    int pasos;
    bool seguir;

    if (CheckCollisionRecs(entidad->rec, plataforma->rect))
    {
        if (plataforma->blocking)
        {
            if (entidad->eje == 0)
            {
                entidad->pos.y -= entidad->velY;
                dir = (entidad->velY > 0) ? 1 : -1;
                pasos = 0;
                entidad->rec.y = entidad->pos.y + dir;
                seguir = true;
                while (seguir)
                {
                    if (!CheckCollisionRecs(entidad->rec, plataforma->rect))
                    {
                        if (pasos < fabsf(entidad->velY))
                        {
                            entidad->pos.y += dir;
                            entidad->rec.y = entidad->pos.y + dir;
                            pasos++;
                        }
                        else
                            seguir = false;
                    }
                    else
                        seguir = false;
                }
                entidad->rec.y = entidad->pos.y;

                if (entidad->velY > 0)
                    entidad->saltar = 1;
                entidad->velY = 0;
            }

            if (entidad->eje == 1)
            {
                entidad->pos.x -= entidad->velX;
                dir = (entidad->velX > 0) ? 1 : -1;
                pasos = 0;
                entidad->rec.x = entidad->pos.x + dir;
                seguir = true;
                while (seguir)
                {
                    if (!CheckCollisionRecs(entidad->rec, plataforma->rect))
                    {
                        if (pasos < fabsf(entidad->velX))
                        {
                            entidad->pos.x += dir;
                            entidad->rec.x = entidad->pos.x + dir;
                            pasos++;
                        }
                        else
                            seguir = false;
                    }
                    else
                        seguir = false;
                }
                entidad->rec.x = entidad->pos.x;
            }
        }
    }
}

// ==================== HABILIDADES ====================

void dash(Player *entidad)
{
    if (entidad->dir == 1)
    {
        entidad->velX = DASH;
    }
    else
    {
        entidad->velX = -DASH;
    }
}

void lanza_sangre()
{

    lanza.rango.x += lanzaDir * VEL_LANZA;

    for (int i = 0; i < numObjetos; i++)
    {
        if (escenario[i].blocking && CheckCollisionRecs(lanza.rango, escenario[i].rect))
        {
            lanzaDuracion = 0;
            return;
        }
    }

    for (int i = 0; i < numEnemigos; i++)
    {
        Enemigo *enemigo = &lista_enemigos[i];
        if (enemigo->estado)
        {
            if (CheckCollisionRecs(lanza.rango, enemigo->base.rec))
            {
                enemigo->base.vida -= (int)roundf(lanza.dano * danoExtra);
                sonido_tocar("golpe");

                // --- NUEVO: RETROCESO CON LANZA ---
                enemigo->base.invul = 0.18F;
                enemigo->base.velX = lanzaDir * 8.0F;
                enemigo->base.velY = -3.0F;

                jugador1.monedas += MONEDAS_GOLPE; // NUEVO
                if (enemigo->base.vida <= 0)
                {
                    enemigo->estado = 0;
                    jugador1.monedas += MONEDAS_MATAR; // antes: += 5
                }
                lanzaDuracion = 0;
                return;
            }
        }
    }
}

// curar (bloqueado hasta dsbloquear)
void curar(Player *entidad)
{
    entidad->vida += CURA_VIDA;
    if (entidad->vida > VIDA_MAX)
        entidad->vida = VIDA_MAX;
    entidad->sangre -= COSTO_CURAR;
}

// ==================== COMBATE ====================

void ataque(Player *atacante)
{
    if (atacante->dir == 1)
        atacante->arma.rango.x = atacante->pos.x + atacante->rec.width;
    else
        atacante->arma.rango.x = atacante->pos.x - atacante->arma.rango.width;
    atacante->arma.rango.y = atacante->pos.y + 30.0F;
    enemigos(*atacante);
}

void impacto(Player *jugador, Enemigo *enemigo)
{
    if (CheckCollisionRecs(jugador->arma.rango, enemigo->base.rec))
    {
        if (enemigo->estado)
        {
            int danio = 0;
            switch (jugador->arma.tipo)
            {
            case 1:
                danio = jugador->arma.dano;
                break;
            }

            if (jugador1.sangre + SANGRE_GOLPE <= SANGRE_MAX)
            {
                jugador1.sangre += SANGRE_GOLPE;
            }
            else
            {
                jugador1.sangre = SANGRE_MAX;
            }
            jugador1.monedas += MONEDAS_GOLPE;

            enemigo->base.vida -= (int)roundf(danio * danoExtra);
            sonido_tocar("golpe");

            // --- NUEVO: RETROCESO AL RECIBIR GOLPE ---
            // --- RETROCESO AL RECIBIR GOLPE ---
            enemigo->base.invul = 0.18F;              // 1. Baja el tiempo (antes era 0.20F)
            enemigo->base.velX = jugador->dir * 8.0F; // 2. Baja la fuerza horizontal (antes era 12.0F)
            enemigo->base.velY = -3.0F;               // 3. Baja el saltito (antes era -4.0F, o pon 0.0F para que no brinquen)
            if (enemigo->base.vida <= 0)
            {
                enemigo->estado = 0;
                jugador1.monedas += MONEDAS_MATAR;
            }
        }
    }
}
void enemigo_ataque(Player &jugador)
{
    bool golpeado = false;

    if (jugador.invul > 0)
        return;
    if (jugador.vida <= 0)
        return;

    for (int i = 0; i < numEnemigos; i++)
    {
        if (!golpeado)
        {
            Enemigo *atacante = &lista_enemigos[i];
            if (atacante->estado)
            {
                if (atacante->base.dir == 1)
                    atacante->ataque.rango.x = atacante->base.pos.x + atacante->base.rec.width;
                else
                    atacante->ataque.rango.x = atacante->base.pos.x - atacante->ataque.rango.width;
                atacante->ataque.rango.y = atacante->base.pos.y;

                if (CheckCollisionRecs(atacante->base.rec, jugador.rec))
                {
                    jugador.vida -= atacante->ataque.dano;
                    jugador.invul = IFRAME;
                    if (jugador.vida <= 0)
                    {
                        jugador.estado = 0;
                        sonido_tocar("perder");
                    }
                    else
                        sonido_tocar("dano");
                    golpeado = true;
                }
            }
        }
    }
}

// ==================== ENEMIGOS ====================

void enemigos(Player jugador)
{
    for (int i = 0; i < numEnemigos; i++)
        impacto(&jugador, &lista_enemigos[i]);
}

void patrulla()
{
    for (int i = 0; i < numEnemigos; i++)
    {
        Enemigo *enemigo = &lista_enemigos[i];

        if (enemigo->estado)
        {
            if (enemigo->dispara)
            {
                cazador(enemigo);
            }
            else
            {
                // Si esta en retroceso por un golpe, solo movemos y restamos tiempo
                if (enemigo->base.invul > 0)
                {
                    enemigo->base.invul -= GetFrameTime();
                    movimiento(&enemigo->base);
                    continue; // Salta la persecucion hasta que termine el retroceso
                }

                float difX = jugador1.pos.x - enemigo->base.pos.x;
                float difY = jugador1.pos.y - enemigo->base.pos.y;

                // Rango de deteccion
                if (fabsf(difX) < 500.0F && fabsf(difY) < 350.0F && fabsf(difX) > 5.0F)
                {
                    enemigo->base.dir = (difX > 0) ? 1 : -1;
                    enemigo->base.velX = enemigo->base.dir * enemigo->velocidad;

                    // 1. Saltar si el jugador esta arriba y cerca en horizontal
                    if (difY < -40.0F && fabsf(difX) < 220.0F && enemigo->base.saltar == 1)
                    {
                        enemigo->base.saltar = 0;
                        enemigo->base.velY = -SALTO;
                    }
                }
                else
                {
                    enemigo->base.velX = 0;
                }

                float xAntes = enemigo->base.pos.x;
                movimiento(&enemigo->base);

                // 2. Si choco con un escalon/plataforma, salta
                if (enemigo->base.velX != 0 && fabsf(enemigo->base.pos.x - xAntes) < 0.5F && enemigo->base.saltar == 1)
                {
                    enemigo->base.saltar = 0;
                    enemigo->base.velY = -SALTO;
                }
            }
        }
    }
}
// el cazador no se mueve, mira al jugador y dispara
void cazador(Enemigo *enemigo)
{
    if (jugador1.pos.x > enemigo->base.pos.x)
        enemigo->base.dir = 1;
    else
        enemigo->base.dir = -1;

    enemigo->base.velX = 0;
    movimiento(&enemigo->base);

    enemigo->recarga -= GetFrameTime();

    if (enemigo->recarga <= 0 && balaDuracion <= 0 && jugador1.vida > 0)
    {
        if (fabsf(jugador1.pos.x - enemigo->base.pos.x) < DISPARO_RANGO)
        {
            enemigo->recarga = DISPARO_ESPERA;
            balaDuracion = BALA_DURACION;
            balaDir = enemigo->base.dir;
            sonido_tocar("lanza");

            if (balaDir == 1)
                bala.rango.x = enemigo->base.pos.x + enemigo->base.rec.width;
            else
                bala.rango.x = enemigo->base.pos.x - bala.rango.width;
            bala.rango.y = enemigo->base.pos.y + 16.0F;
        }
    }
}

// la bala avanza, choca con paredes y le quita vida al jugador
void bala_enemiga(Player *jugador)
{
    bala.rango.x += balaDir * VEL_BALA;

    // chocar con paredes/plataformas
    for (int i = 0; i < numObjetos; i++)
    {
        if (escenario[i].blocking && CheckCollisionRecs(bala.rango, escenario[i].rect))
        {
            balaDuracion = 0;
            return;
        }
    }

    // chocar con el jugador
    if (jugador->invul <= 0 && jugador->vida > 0)
    {
        if (CheckCollisionRecs(bala.rango, jugador->rec))
        {
            jugador->vida -= bala.dano;
            jugador->invul = IFRAME;
            if (jugador->vida <= 0)
            {
                jugador->estado = 0;
                sonido_tocar("perder");
            }
            else
                sonido_tocar("dano");
            balaDuracion = 0;
        }
    }
}