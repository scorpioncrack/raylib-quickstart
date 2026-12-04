#pragma once
#include "raylib.h"
#include <math.h>


// ====================== INICIALIZACION ======================
void jefe_iniciar()
{
    jefe.caja = {950.0F, JEFE_PISO_Y - JEFE_ALTO, JEFE_ANCHO, JEFE_ALTO};
    jefe.vida = JEFE_VIDA_MAX;
    jefe.vivo = true;
    jefe.mirada = -1;

    jefe.estado = JEFE_SALTO;
    jefe.tiempoEstado = TIEMPO_SALTO;
    jefe.filaAnim = 0;
    jefe.cuadroAnim = 0;
    jefe.tiempoAnim = 0.0F;
    jefe.invul = 0.0F;
    jefe.ataqueHecho = false;

    for (int idx = 0; idx < MAX_ONDAS_PISO; idx++)
        ondasPiso[idx].activa = false;
    for (int idx = 0; idx < MAX_RAYOS_CIELO; idx++)
        rayosCielo[idx].activo = false;
}

static void jefe_cambiar_estado(int nuevoEstado, float duracion)
{
    jefe.estado = nuevoEstado;
    jefe.tiempoEstado = duracion;
    jefe.filaAnim = nuevoEstado;
    jefe.cuadroAnim = 0;
    jefe.tiempoAnim = 0.0F;
    jefe.ataqueHecho = false;
}

// ====================== FASE 1: SALTO DE LADO A LADO ======================
void jefe_fase_salto(Player *prota, float delta)
{
    if (!jefe.ataqueHecho)
    {
        jefe.saltoInicioX = jefe.caja.x;
        jefe.saltoMetaX = (jefe.caja.x > ANCHO_PANTALLA / 2.0F) ? 140.0F : (ANCHO_PANTALLA - JEFE_ANCHO - 140.0F);
        jefe.mirada = (jefe.saltoMetaX > jefe.saltoInicioX) ? 1 : -1;
        jefe.ataqueHecho = true;
    }

    float progreso = 1.0F - (jefe.tiempoEstado / TIEMPO_SALTO);
    if (progreso < 0.0F) progreso = 0.0F;
    if (progreso > 1.0F) progreso = 1.0F;

    jefe.caja.x = jefe.saltoInicioX + (jefe.saltoMetaX - jefe.saltoInicioX) * progreso;
    float arcoSalto = sinf(progreso * PI) * 260.0F;
    jefe.caja.y = (JEFE_PISO_Y - JEFE_ALTO) - arcoSalto;

    jefe.cuadroAnim = (progreso > 0.15F && progreso < 0.85F) ? 3 : 1;

    if (jefe.tiempoEstado <= 0.0F)
    {
        jefe.caja.y = JEFE_PISO_Y - JEFE_ALTO;
        jefe.mirada = (prota->rec.x > jefe.caja.x) ? 1 : -1;
        jefe_cambiar_estado(JEFE_GOLPE_PISO, TIEMPO_GOLPE_PISO);
    }
}

// ====================== FASE 2: GOLPE AL PISO (ONDAS) ======================
void jefe_fase_golpe_piso(Player *prota, float delta)
{
    float pasado = TIEMPO_GOLPE_PISO - jefe.tiempoEstado;
    if (pasado < 0.6F)
        jefe.cuadroAnim = (int)(pasado / 0.3F);
    else
        jefe.cuadroAnim = 2 + (((int)(pasado * 10)) % 2);

    if (pasado >= 0.6F && !jefe.ataqueHecho)
    {
        jefe.ataqueHecho = true;

        // Nacen compactas (48x34 px) y se expanden al avanzar
        ondasPiso[0].caja = {jefe.caja.x, JEFE_PISO_Y - 34.0F, 48.0F, 34.0F};
        ondasPiso[0].velX = -460.0F;
        ondasPiso[0].activa = true;

        ondasPiso[1].caja = {jefe.caja.x + jefe.caja.width, JEFE_PISO_Y - 34.0F, 48.0F, 34.0F};
        ondasPiso[1].velX = 460.0F;
        ondasPiso[1].activa = true;
    }

    if (jefe.tiempoEstado <= 0.0F)
    {
        jefe_cambiar_estado(JEFE_RAYOS_CIELO, TIEMPO_RAYOS_CIELO);
    }
}

// ====================== FASE 3: RAYOS DEL CIELO ======================
void jefe_fase_rayos_cielo(Player *prota, float delta)
{
    float pasado = TIEMPO_RAYOS_CIELO - jefe.tiempoEstado;

    if (pasado < 0.7F)
    {
        jefe.caja.x += jefe.mirada * 220.0F * delta;
        if (jefe.caja.x < 60) jefe.caja.x = 60;
        if (jefe.caja.x > ANCHO_PANTALLA - JEFE_ANCHO - 60) jefe.caja.x = ANCHO_PANTALLA - JEFE_ANCHO - 60;
        jefe.cuadroAnim = 1;
    }
    else
    {
        jefe.cuadroAnim = 2 + (((int)(pasado * 12)) % 2);
    }

    if (pasado >= 0.7F && !jefe.ataqueHecho)
    {
        jefe.ataqueHecho = true;
        for (int idx = 0; idx < MAX_RAYOS_CIELO; idx++)
        {
            float rayoX = (idx == 0) ? prota->rec.x : (float)GetRandomValue(100, ANCHO_PANTALLA - 140);
            rayosCielo[idx].caja = {rayoX, 0.0F, 44.0F, JEFE_PISO_Y};
            rayosCielo[idx].aviso = 0.85F;
            rayosCielo[idx].descarga = 0.45F;
            rayosCielo[idx].activo = true;
        }
    }

    if (jefe.tiempoEstado <= 0.0F)
    {
        jefe_cambiar_estado(JEFE_DESCANSO, TIEMPO_DESCANSO);
    }
}

// ====================== FASE 4: DESCANSO VULNERABLE ======================
void jefe_fase_descanso(Player *prota, float delta)
{
    jefe.tiempoAnim += delta;
    if (jefe.tiempoAnim >= 0.25F)
    {
        jefe.tiempoAnim = 0.0F;
        jefe.cuadroAnim = (jefe.cuadroAnim + 1) % 4;
    }

    // Solo en este estado el jugador puede bajarle vida
    if (jefe.invul <= 0.0F)
    {
        bool herido = false;

        if (espadaVisible > 0 && CheckCollisionRecs(prota->arma.rango, jefe.caja))
        {
            jefe.vida -= 10;
            herido = true;
        }
        else if (lanzaDuracion > 0 && CheckCollisionRecs(lanza.rango, jefe.caja))
        {
            jefe.vida -= 15;
            lanzaDuracion = 0;
            herido = true;
        }

        if (herido)
        {
            jefe.invul = 0.35F;
            if (jefe.vida <= 0)
            {
                jefe.vida = 0;
                jefe.vivo = false;
                return;
            }
        }
    }

    if (jefe.tiempoEstado <= 0.0F)
    {
        jefe_cambiar_estado(JEFE_SALTO, TIEMPO_SALTO);
    }
}

// ====================== LOGICA PRINCIPAL ======================
void jefe_correr(Player *prota)
{
    if (!jefe.vivo)
        return;

    float delta = GetFrameTime();
    jefe.tiempoEstado -= delta;
    if (jefe.invul > 0.0F)
        jefe.invul -= delta;

    // 1. Ejecutar fase activa
    switch (jefe.estado)
    {
    case JEFE_SALTO:
        jefe_fase_salto(prota, delta);
        break;
    case JEFE_GOLPE_PISO:
        jefe_fase_golpe_piso(prota, delta);
        break;
    case JEFE_RAYOS_CIELO:
        jefe_fase_rayos_cielo(prota, delta);
        break;
    case JEFE_DESCANSO:
        jefe_fase_descanso(prota, delta);
        break;
    }

    // 2. Actualizar ondas expansivas del piso
    for (int idx = 0; idx < MAX_ONDAS_PISO; idx++)
    {
        if (!ondasPiso[idx].activa)
            continue;

        ondasPiso[idx].caja.x += ondasPiso[idx].velX * delta;

        // Se expande horizontalmente hasta 140 px de largo mientras avanza
        if (ondasPiso[idx].caja.width < 140.0F)
        {
            ondasPiso[idx].caja.width += 120.0F * delta;
            if (ondasPiso[idx].velX < 0)
                ondasPiso[idx].caja.x -= 120.0F * delta;
        }

        if (ondasPiso[idx].caja.x < -160 || ondasPiso[idx].caja.x > ANCHO_PANTALLA + 160)
            ondasPiso[idx].activa = false;

        if (prota->invul <= 0 && CheckCollisionRecs(prota->rec, ondasPiso[idx].caja))
        {
            prota->vida--;
            prota->invul = 1.0F;
        }
    }

    // 3. Actualizar rayos del cielo
    for (int idx = 0; idx < MAX_RAYOS_CIELO; idx++)
    {
        if (!rayosCielo[idx].activo)
            continue;

        if (rayosCielo[idx].aviso > 0.0F)
        {
            rayosCielo[idx].aviso -= delta;
        }
        else
        {
            rayosCielo[idx].descarga -= delta;
            if (prota->invul <= 0 && CheckCollisionRecs(prota->rec, rayosCielo[idx].caja))
            {
                prota->vida--;
                prota->invul = 1.0F;
            }
            if (rayosCielo[idx].descarga <= 0.0F)
                rayosCielo[idx].activo = false;
        }
    }

    // 4. Dano por contacto directo (excepto en descanso)
    if (jefe.estado != JEFE_DESCANSO && prota->invul <= 0 && CheckCollisionRecs(prota->rec, jefe.caja))
    {
        prota->vida--;
        prota->invul = 1.0F;
    }
}

// ====================== DIBUJO ======================
void jefe_dibujar()
{
    if (!jefe.vivo)
        return;

    // 1. Dibujar Jefe (cuadricula 4x4)
    if (texJefe.id != 0)
    {
        float anchoFrame = texJefe.width / 4.0F;
        float altoFrame = texJefe.height / 4.0F;
        float anchoOri = (jefe.mirada < 0) ? -anchoFrame : anchoFrame;

        Rectangle origen = {jefe.cuadroAnim * anchoFrame, jefe.filaAnim * altoFrame, anchoOri, altoFrame};
        float escala = 0.65F;
        float anchoDes = anchoFrame * escala;
        float altoDes = altoFrame * escala;
        Rectangle destino = {
            jefe.caja.x + jefe.caja.width / 2.0F - anchoDes / 2.0F,
            jefe.caja.y + jefe.caja.height - altoDes,
            anchoDes, altoDes
        };

        Color tinte = WHITE;
        if (jefe.invul > 0.0F && ((int)(jefe.invul * 15) % 2 == 0))
            tinte = RED;

        DrawTexturePro(texJefe, origen, destino, Vector2{0, 0}, 0.0F, tinte);
    }

    // 2. Dibujar Ondas Expansivas del Piso
    for (int idx = 0; idx < MAX_ONDAS_PISO; idx++)
    {
        if (!ondasPiso[idx].activa)
            continue;

        if (texOndaPiso.id != 0)
        {
            int numCuadros = 4;
            int cuadro = ((int)(GetTime() * 14.0F)) % numCuadros;
            float anchoFrame = texOndaPiso.width / (float)numCuadros;
            float altoFrame = (float)texOndaPiso.height;
            float anchoOri = (ondasPiso[idx].velX < 0) ? -anchoFrame : anchoFrame;

            Rectangle origen = {cuadro * anchoFrame, altoFrame * 0.43F, anchoOri, altoFrame * 0.17F};
            float anchoDes = ondasPiso[idx].caja.width;
            float altoDes = 38.0F;
            Rectangle destino = {
                ondasPiso[idx].caja.x,
                JEFE_PISO_Y - altoDes,
                anchoDes, altoDes
            };
            DrawTexturePro(texOndaPiso, origen, destino, Vector2{0, 0}, 0.0F, WHITE);
        }
        else
        {
            DrawRectangleRec(ondasPiso[idx].caja, PURPLE);
            DrawRectangle(ondasPiso[idx].caja.x + 8, ondasPiso[idx].caja.y + 6,
                          ondasPiso[idx].caja.width - 16, ondasPiso[idx].caja.height - 6, VIOLET);
        }
    }

    // 3. Dibujar Rayos del Cielo
    for (int idx = 0; idx < MAX_RAYOS_CIELO; idx++)
    {
        if (!rayosCielo[idx].activo)
            continue;

        if (rayosCielo[idx].aviso > 0.0F)
        {
            DrawRectangle(rayosCielo[idx].caja.x + 18, 0, 8, (int)JEFE_PISO_Y, Fade(PURPLE, 0.45F));
        }
        else
        {
            DrawRectangleRec(rayosCielo[idx].caja, PURPLE);
            DrawRectangle(rayosCielo[idx].caja.x + 12, 0, rayosCielo[idx].caja.width - 24, (int)JEFE_PISO_Y, WHITE);
        }
    }

    // 4. Barra de Vida del Jefe
    int barraAncho = 360;
    int barraX = ANCHO_PANTALLA - barraAncho - 30;
    DrawText("GUARDIAN DEL ABISMO", barraX, 20, 22, PURPLE);
    DrawRectangle(barraX, 48, barraAncho, 22, Fade(BLACK, 0.7F));
    DrawRectangle(barraX, 48, (int)(barraAncho * ((float)jefe.vida / JEFE_VIDA_MAX)), 22, PURPLE);
    DrawRectangleLines(barraX, 48, barraAncho, 22, WHITE);
}