#include <stdio.h>
#include <dos.h>
#include <conio.h>
#include <stdlib.h>

int mouse_estado = 0;
int mouse_coordx = 0;
int mouse_coordy = 0;
char mouse_fila = 0;
char mouse_columna = 0;
char flag_salir = 't';

// --- Funciones del Mouse y Pantalla (Tus funciones base) ---

void inicializa_mouse() { asm { mov ax, 000h; int 33h } }
void mostrar_mouse()    { asm { mov ax, 01h;  int 33h } }
void ocultar_mouse()    { asm { mov ax, 02h;  int 33h } }

void ventana(char f1, char c1, char f2, char c2, unsigned char atributo) {
    asm {
        mov ax, 0600h
        mov bh, atributo
        mov ch, f1
        mov cl, c1
        mov dh, f2
        mov dl, c2
        int 10h
    }
}

void cls() {
    ventana(0, 0, 24, 79, 0x0f);
}

// --- NUEVAS FUNCIONES EN ASM PARA EL SONIDO ---

void sonar(int frecuencia) {
    unsigned int divisor = 1193180L / frecuencia;
    
    asm {
        // Configurar el temporizador (Timer 2)
        mov al, 0B6h
        out 43h, al
        
        // Enviar el divisor (byte bajo primero, luego alto)
        mov ax, divisor
        out 42h, al         // Byte bajo
        mov al, ah
        out 42h, al         // Byte alto
        
        // Encender el PC Speaker
        in al, 61h
        or al, 03h          // Activa los bits 0 y 1 para prender el speaker
        out 61h, al
    }
}

void no_sonar() {
    asm {
        // Apagar el PC Speaker
        in al, 61h
        and al, 0FCh        // Apaga los bits 0 y 1
        out 61h, al
    }
}

// --- Dibujo de la Interfaz del Piano ---

void dibujar_piano() {
    cls();
    // Dibujamos las 8 teclas. Cada tecla medirá 9 columnas de ancho.
    // Dejamos divisiones usando azul de fondo (0x1f) para simular los bordes.
    
    ventana(4,  2, 20, 10, 0x7f); // DO   (Gris/Blanco)
    ventana(4, 12, 20, 20, 0x7f); // RE
    ventana(4, 22, 20, 30, 0x7f); // MI
    ventana(4, 32, 20, 40, 0x7f); // FA
    ventana(4, 42, 20, 50, 0x7f); // SOL
    ventana(4, 52, 20, 60, 0x7f); // LA
    ventana(4, 62, 20, 70, 0x7f); // SI
    ventana(4, 72, 20, 77, 0x7f); // DO5
    
    // Un letrero arriba informativo
    ventana(1, 15, 2, 65, 0x3f);
    // Nota: Como no tenemos printText a la mano, puedes poner texto con gotoxy de C estándar si gustas
}

void bucle_piano() {
    inicializa_mouse();
    dibujar_piano();
    mostrar_mouse();

    while (flag_salir != 'f') {
        // Capturar estado del mouse
        asm {
            mov ax, 03h; int 33h
            mov mouse_estado, bx; mov mouse_coordx, cx; mov mouse_coordy, dx
            mov ax, mouse_coordx; mov bl, 8; div bl; mov mouse_columna, al
            mov ax, mouse_coordy; mov bl, 8; div bl; mov mouse_fila, al
        }

        // Clic derecho para salir
        if (mouse_estado == 2) {
            flag_salir = 'f';
        }

        // Si se presiona el clic izquierdo Y estamos en el rango vertical de las teclas (filas 4 a 20)
        if (mouse_estado == 1 && mouse_fila >= 4 && mouse_fila <= 20) {
            
            // Evaluamos la columna para saber qué tecla se presionó
            if (mouse_columna >= 2 && mouse_columna <= 10) {
                sonar(261); // DO
            }
            else if (mouse_columna >= 12 && mouse_columna <= 20) {
                sonar(294); // RE
            }
            else if (mouse_columna >= 22 && mouse_columna <= 30) {
                sonar(329); // MI
            }
            else if (mouse_columna >= 32 && mouse_columna <= 40) {
                sonar(349); // FA
            }
            else if (mouse_columna >= 42 && mouse_columna <= 50) {
                sonar(392); // SOL
            }
            else if (mouse_columna >= 52 && mouse_columna <= 60) {
                sonar(440); // LA
            }
            else if (mouse_columna >= 62 && mouse_columna <= 70) {
                sonar(493); // SI
            }
            else if (mouse_columna >= 72 && mouse_columna <= 77) {
                sonar(523); // DO5
            }
            else {
                no_sonar(); // Si está en los espacios entre teclas
            }
        } 
        else {
            // Si no está presionando el clic o se sale de las teclas, el piano se calla
            no_sonar();
        }

        delay(15); // Respuesta rápida para evitar lag al tocar
    }
}

int main() {
    bucle_piano();
    no_sonar(); // Asegurar que quede apagado al salir
    ocultar_mouse();
    cls();
    printf("Piano cerrado correctamente.\n");
    system("pause");
    return 0;
}