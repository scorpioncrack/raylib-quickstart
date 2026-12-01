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

<<<<<<< HEAD
=======
        // musica segun el estado (si ya suena esa, no se reinicia)
>>>>>>> fb5286067946236280f78c785c5d734d41474e11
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
            menu_actualizar();
            break;
        case ESTADO_OPCIONES:
            opciones_actualizar();
            break;
        case ESTADO_JUEGO:
        {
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
<<<<<<< HEAD
        {
            fondo1(fondos[fondo_inicial]);

            corazones_vida(&jugador1);

           plataformas_correr();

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

            for (int i = 0; i < numEnemigos; i++)
            {
                if (lista_enemigos[i].estado)
                    DrawRectangleRec(lista_enemigos[i].base.rec, lista_enemigos[i].color);
            }

            if (espadaVisible > 0)
                DrawRectangleRec(jugador1.arma.rango, jugador1.arma.color);

            if (lanzaDuracion > 0)
                DrawRectangleRec(lanza.rango, lanza.color);

            tienda_dibujar_menu(&jugador1);
=======
            juego_dibujar();
>>>>>>> fb5286067946236280f78c785c5d734d41474e11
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