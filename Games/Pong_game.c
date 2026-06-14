#include <raylib.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

int main(void) {

    InitWindow(800, 600, "Mi Lienzo");
    SetTargetFPS(60);

    //Balon
    float PosX = (float)(rand() % 601 + 100);
    float PosY = (float)(rand() % 401 + 100);
    float velocidadX = (rand() % 2 == 0) ? 5.0f : -5.0f;
    float velocidadY = (rand() % 2 == 0) ? 5.0f : -5.0f;
    float radio = 30;

    //Paleta
    float paletaX = 350;
    float paletaAncho = 120.0f;
    float paletaAlto = 20.0f;

    while (!WindowShouldClose()) {

        BeginDrawing();

            PosX += velocidadX;
            PosY += velocidadY;

            velocidadX *= (PosX + radio >= 800 || PosX - radio <= 0) ? -1.0f : 1.0f;
            velocidadY *= (PosY + radio >= 600 || PosY - radio <= 0) ? -1.0f : 1.0f;

            //Movimiento
            if (IsKeyDown(KEY_LEFT))  paletaX -= 7.0f; // Se mueve a la izquierda
            if (IsKeyDown(KEY_RIGHT)) paletaX += 7.0f; // Se mueve a la derecha 

            //Colision
            if (PosY + radio >= 550 && PosX >= paletaX && PosX <= paletaX + paletaAncho) {
                velocidadY *= -1.0f;
                PosY = 550 - radio;
            }

            //Mapa_Boundaries
            if (paletaX < 0) {
                paletaX = 0;
            } 
            else if (paletaX + paletaAncho > 800)
            {
                paletaX = 800 - paletaAncho;
            }
            

            ClearBackground(RAYWHITE);
            
            // Dibujamos el círculo en el centro
            DrawCircle(PosX, PosY, radio, RED);
            //Dibujamos el Rectangulo
            DrawRectangleRounded((Rectangle){ paletaX, 550, paletaAncho, paletaAlto }, 1.0f, 16, BLUE);DrawRectangle((int)paletaX, 550, (int)paletaAncho, (int)paletaAlto, BLUE);
            
        EndDrawing(); // <-- ¡ESTA LÍNEA ES OBLIGATORIA!

    }

    CloseWindow();

    return 0;
}