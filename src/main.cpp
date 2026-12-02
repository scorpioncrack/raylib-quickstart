#include "visuales.h" // trae eventos.h, propiedades.h, mas.h y sonido.h

int main()
{
    InitWindow(1920, 1080, "THE ABYSS");
    ToggleBorderlessWindowed();
    SearchAndSetResourceDir("resources");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    sonido_iniciar();
    visuales_cargar();

    if (jugador1.tipo == 1)
        jugador1.arma = espada;

    while (!WindowShouldClose())
    {
        if (salir)
            break;

        // ---------- ACTUALIZAR ----------
        sonido_actualizar();

        // musica segun el estado (si ya suena esa, no se reinicia)
        if (estado == ESTADO_JUEGO)
        {
            if (jugador1.vida > 0)
                musica_tocar("cueva");
            else
                musica_parar();
        }
        else
            musica_tocar("menu");

       // musica segun el estado
        if (estado == ESTADO_JUEGO)
            musica_tocar("cueva");
        else if (estado == ESTADO_GAMEOVER)
            musica_parar();
        else
            musica_tocar("menu");

        switch (estado)
        {
        case ESTADO_MENU:
            menu_actualizar();
            break;
        case ESTADO_OPCIONES:
            opciones_actualizar();
            break;
        case ESTADO_GAMEOVER: // <--- NUEVO
            gameover_actualizar();
            break;
        case ESTADO_JUEGO:
        {
            // Si se queda sin vidas, mandar a Game Over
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
                    paus = true;
            }

            if (paus)
                estado = ESTADO_MENU;
            else
            {
                tienda_actualizar(&jugador1, fondo_inicial);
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
            menu_dibujar();
            break;
        case ESTADO_OPCIONES:
            opciones_dibujar();
            break;
        case ESTADO_JUEGO:
            juego_dibujar();
            break;
        case ESTADO_GAMEOVER: // <--- NUEVO
            gameover_dibujar();
            break;
        }

        EndDrawing();
    }

    // ---------- LIBERAR ----------
    sonido_cerrar();
    visuales_descargar();
    CloseWindow();
    return 0;
}