#include "visuales.h"

int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_HIGHDPI);
    InitWindow(1280, 720, "THE ABYSS");
    int monitor = GetCurrentMonitor();
    SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
    ToggleBorderlessWindowed();
    SearchAndSetResourceDir("resources");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    RenderTexture2D lienzo = LoadRenderTexture(ANCHO_PANTALLA, LARGO_pantalla);
    SetTextureFilter(lienzo.texture, TEXTURE_FILTER_BILINEAR);

    sonido_iniciar();
    visuales_cargar();

    if (jugador1.tipo == 1)
    {
        jugador1.arma = espada;
    }

    while (!WindowShouldClose())
    {
        if (salir)
        {
            break;
        }

        sonido_actualizar();

        if (estado == ESTADO_JUEGO)
        {
            if (fondo_inicial == 8)
            {
                musica_tocar("jefe");
            }
            else
            {
                musica_tocar("cueva");
            }
        }
        else
        {
            if (estado == ESTADO_GAMEOVER)
            {
                musica_parar();
            }
            else
            {
                musica_tocar("menu");
            }
        }

        switch (estado)
        {
        case ESTADO_MENU:
            menu_actualizar();
            break;
        case ESTADO_CLASIFICACIONES:
            clasificaciones_actualizar();
            break;
        case ESTADO_OPCIONES:
            opciones_actualizar();
            break;
        case ESTADO_GAMEOVER:
            gameover_actualizar();
            break;
        case ESTADO_VICTORIA:
            victoria_actualizar();
            break;
        case ESTADO_JUEGO:
        {
            if (jugador1.vida <= 0)
            {
                gameOverSel = 0;
                estado = ESTADO_GAMEOVER;
                break;
            }

            bool paus = false;
            if (IsKeyPressed(KEY_ESCAPE))
            {
                if (!tienda_abierta())
                {
                    paus = true;
                }
            }

            if (paus)
            {
                estado = ESTADO_MENU;
            }
            else
            {
                tienda_actualizar(&jugador1, fondo_inicial);
                if (!tienda_abierta())
                {
                    act_jug(&jugador1);
                    pantallas(&jugador1);
                    actualizar_animacion(&jugador1);
                    anim_murc();

                    if (fondo_inicial == 8)
                    {
                        jefe_correr(&jugador1);
                        if (!jefe.vivo)
                        {
                            guardar_tiempo(tiempoPartida);
                            victoriaSel = 0;
                            estado = ESTADO_VICTORIA;
                        }
                    }
                }
            }
            break;
        }
        }

        BeginTextureMode(lienzo);
        ClearBackground(GRAY);

        switch (estado)
        {
        case ESTADO_MENU:
            menu_dibujar();
            break;
        case ESTADO_CLASIFICACIONES:
            clasificaciones_dibujar();
            break;
        case ESTADO_OPCIONES:
            opciones_dibujar();
            break;
        case ESTADO_JUEGO:
            juego_dibujar();
            break;
        case ESTADO_GAMEOVER:
            gameover_dibujar();
            break;
        case ESTADO_VICTORIA:
            victoria_dibujar();
            break;
        }

        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);

        float sw = (float)GetScreenWidth();
        float sh = (float)GetScreenHeight();
        float escala = fminf(sw / ANCHO_PANTALLA, sh / LARGO_pantalla);
        float anchoFinal = ANCHO_PANTALLA * escala;
        float altoFinal = LARGO_pantalla * escala;

        Rectangle origen = {0.0F, 0.0F, (float)lienzo.texture.width, -(float)lienzo.texture.height};
        Rectangle destino = {(sw - anchoFinal) * 0.5F, (sh - altoFinal) * 0.5F, anchoFinal, altoFinal};
        DrawTexturePro(lienzo.texture, origen, destino, Vector2{0, 0}, 0.0F, WHITE);

        EndDrawing();
    }

    UnloadRenderTexture(lienzo);
    sonido_cerrar();
    visuales_descargar();
    CloseWindow();
    return 0;
}