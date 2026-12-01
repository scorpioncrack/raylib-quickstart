#include "eventos.h"
#include "visuales.h"
#include "plataf.h"
#include "enemigos.h"
#include "hud.h" //alv
#include "menu.h"
#include "sonido.h"

int main()
{
    InitWindow(1920, 1080, "THE ABYSS");
    ToggleBorderlessWindowed();
    SearchAndSetResourceDir("resources");
    SetExitKey(KEY_NULL);
    sonido_iniciar();

    Texture2D jugador_text = LoadTexture("protagonista/personaje_principal.png");
    Texture2D murc_text = LoadTexture("protagonista/personaje_volar.png");
    fondos[0] = LoadTexture("fondo1.png");
    fondos[1] = LoadTexture("fondo2.png");
    fondos[2] = LoadTexture("fondo1.png");

    corazon_rojo = LoadTexture("vida/vida_llena.png");
    corazon_oscuro = LoadTexture("vida/vida_vacia.png");
    golpe_text = LoadTexture("efectos/golpe.png"); // <- NUEVO
    SetTextureFilter(golpe_text, TEXTURE_FILTER_POINT);

    areas[0].rect = {0.0F, 0.0F, 10.0F, (float)LARGO_pantalla};
    areas[1].rect = {(float)(ANCHO_PANTALLA - 10), 0.0F, 10.0F, (float)LARGO_pantalla};

    SetTextureFilter(jugador_text, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(murc_text, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(60);

    tienda_cargar();

    switch (jugador1.tipo)
    {
    case 1:
        jugador1.arma = espada;
        break;
    }

    while (!WindowShouldClose() && !salir)
    {
        // ---------- ACTUALIZAR ----------
        sonido_actualizar();

        // música según la pantalla (si ya suena esa, no se reinicia)
        // música según la pantalla (si ya suena esa, no se reinicia)
        if (estado == ESTADO_JUEGO)
        {
            if (jugador1.vida > 0)
                musica_tocar("cueva");
            else
                musica_parar();
        }
        else
            musica_tocar("menu");

        switch (estado)
        {
        case ESTADO_MENU:
        {
            menu_actualizar();
            break;
        }
        case ESTADO_OPCIONES:
        {
            opciones_actualizar();
            break;
        }
        case ESTADO_JUEGO:
        {
            if (IsKeyPressed(KEY_ESCAPE) && !tienda_abierta())
            {
                estado = ESTADO_MENU;
            }
            else
            {
                tienda_actualizar(&jugador1, fondo_inicial); // siempre, fuera del if

                if (!tienda_abierta())
                {

                    act_jug(&jugador1);
                    pantallas(&jugador1);
                    actualizar_animacion(&jugador1);
                    anim_murc();
                }
            }
            break;
        }
        }

        // ---------- DIBUJAR ----------
        BeginDrawing();
        ClearBackground(GRAY);

        switch (estado)
        {
        case ESTADO_MENU:
        {
            menu_dibujar(fondos[0]);
            break;
        }
        case ESTADO_OPCIONES:
        {
            opciones_dibujar(fondos[0]);
            break;
        }
        case ESTADO_JUEGO:
        {
            fondo1(fondos[fondo_inicial]);

            corazones_vida(&jugador1);
            hud_correr(&jugador1); // nuevo alv

            plataformas_correr(&jugador1); // yoalvaro
            recompensas_correr(&jugador1, fondo_inicial);

            tienda_dibujar_icono(&jugador1, fondo_inicial);

            Color tinte = WHITE;
            if (jugador1.invul > 0)
            {
                if ((int)(jugador1.invul * 10) % 2 == 0)
                    tinte = Fade(WHITE, 0.3F);
            }

            if (jugador1.volar)
                dibujar_murc(murc_text, &jugador1, tinte);
            else
                dibujar_jugador(jugador_text, &jugador1, tinte);

            enemigos_correr(fondo_inicial); // yoalvao

            dibujar_golpe(&jugador1);

            if (lanzaDuracion > 0)
                DrawRectangleRec(lanza.rango, lanza.color);

            if (balaDuracion > 0)
            {
                int cx = (int)(bala.rango.x + bala.rango.width / 2);
                int cy = (int)(bala.rango.y + bala.rango.height / 2);
                DrawCircle(cx, cy, 12, MAROON);
                DrawCircle(cx, cy, 6, RED);
            }

            tienda_dibujar_menu(&jugador1);
            break;
        }
        }

        EndDrawing();
    }

    // ---------- LIBERAR ----------
    sonido_cerrar();
    tienda_descargar();
    UnloadTexture(fondos[0]);
    UnloadTexture(fondos[1]);
    UnloadTexture(fondos[2]);
    UnloadTexture(jugador_text);
    UnloadTexture(murc_text);
    UnloadTexture(corazon_rojo);
    UnloadTexture(corazon_oscuro);
    UnloadTexture(golpe_text);
    CloseWindow();
    return 0;
}