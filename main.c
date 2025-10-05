#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TOKENS 100
#define TOKEN_LEN  13  //12 caracteres + '\0'
#define FILE_NAME "historial.json"

//historial en memoria
char tokensProbados[MAX_TOKENS][TOKEN_LEN];
int totalProbados = 0;
char tokensCreados[MAX_TOKENS][TOKEN_LEN];
int totalCreados = 0;

//funciones auxiliares
int esMayuscula(char c) { return c >= 'A' && c <= 'Z'; }
int esMinuscula(char c) { return c >= 'a' && c <= 'z'; }
int esDigito(char c) { return c >= '0' && c <= '9'; }
int esImpar(char c) { return c=='1'||c=='3'||c=='5'||c=='7'||c=='9'; }

//AFD para validar tokens
int validarToken(const char *token) {
    int estado = 0;
    int i = 0;
    char c;

    while ((c = token[i]) != '\0') {
        switch (estado) {
            case 0:
                if (esMayuscula(c)) estado = 1;
                else estado = 7;
                break;
            case 1:
                if (esMayuscula(c)) estado = 2;
                else estado = 7;
                break;
            case 2:
                if (esMayuscula(c)) estado = 3;
                else estado = 7;
                break;
            case 3:
                if (c >= '1' && c <= '9') estado = 4;
                else estado = 7;
                break;
            case 4:
                if (esDigito(c)) {
                    if (i == 6) estado = 4; 
                    else if (i == 7) {
                        if (c == '_') estado = 5;
                        else estado = 7;
                    }
                } else if (c == '_') {
                    estado = 5;
                } else estado = 7;
                break;
            case 5:
                if (esMinuscula(c) || esDigito(c)) estado = 5;
                else estado = 7;
                break;
            default:
                estado = 7;
        }
        i++;
    }

    if (i == 12 && esImpar(token[11]) && estado == 5) {
        return 1;
    }
    return 0;
}

//generar token valido
void generarToken(char *token) {
    int i;
    for (i = 0; i < 3; i++) token[i] = 'A' + rand()%26;
    token[3] = '1' + rand()%9;
    for (i = 4; i < 7; i++) token[i] = '0' + rand()%10;
    token[7] = '_';
    for (i = 8; i < 11; i++) {
        if (rand()%2) token[i] = 'a' + rand()%26;
        else token[i] = '0' + rand()%10;
    }
    char impares[] = {'1','3','5','7','9'};
    token[11] = impares[rand()%5];
    token[12] = '\0';
}

//guardar historial en archivo JSON
void guardarHistorial() {
    FILE *f = fopen(FILE_NAME, "w");
    if (!f) {
        printf("Error al abrir archivo para guardar historial.\n");
        return;
    }
    fprintf(f, "{\n");
    fprintf(f, "  \"tokensProbados\": [\n");
    for (int i = 0; i < totalProbados; i++) {
        fprintf(f, "    \"%s\"%s\n", tokensProbados[i], (i == totalProbados-1) ? "" : ",");
    }
    fprintf(f, "  ],\n");
    fprintf(f, "  \"tokensCreados\": [\n");
    for (int i = 0; i < totalCreados; i++) {
        fprintf(f, "    \"%s\"%s\n", tokensCreados[i], (i == totalCreados-1) ? "" : ",");
    }
    fprintf(f, "  ]\n");
    fprintf(f, "}\n");
    fclose(f);
}


//cargar historial desde archivo JSON

void cargarHistorial() {
    FILE *f = fopen(FILE_NAME, "r");
    if (!f) return;

    char linea[256];
    while (fgets(linea, sizeof(linea), f)) {
        char token[TOKEN_LEN];
        if (strstr(linea, "tokensProbados") || strstr(linea, "tokensCreados")) continue;
        if (sscanf(linea, " \"%12[^\"]\"", token) == 1) {
            if (totalProbados < MAX_TOKENS) {
                strcpy(tokensProbados[totalProbados++], token);
            }
        }
    }
    fclose(f);
}


//mostrar historial

void mostrarHistorial() {
    printf("\n--- Tokens Probados ---\n");
    for (int i = 0; i < totalProbados; i++) {
        printf("%d) %s\n", i+1, tokensProbados[i]);
    }
    printf("\n--- Tokens Creados ---\n");
    for (int i = 0; i < totalCreados; i++) {
        printf("%d) %s\n", i+1, tokensCreados[i]);
    }
}


//menu principal

int main() {
    srand(time(NULL));
    int opcion;
    char token[TOKEN_LEN];

    cargarHistorial();

    do {
        printf("\n===== MENU =====\n");
        printf("1. Probar un token\n");
        printf("2. Crear token nuevo válido\n");
        printf("3. Mostrar historial\n");
        printf("0. Salir\n");
        printf("Opción: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1:
                printf("Ingrese el token a probar (12 caracteres): ");
                scanf("%s", token);
                if (validarToken(token)) {
                    printf("Token VALIDO ✅\n");
                } else {
                    printf("Token INVALIDO ❌\n");
                }
                if (totalProbados < MAX_TOKENS) {
                    strcpy(tokensProbados[totalProbados++], token);
                }
                guardarHistorial();
                break;
            case 2:
                generarToken(token);
                printf("Token generado: %s\n", token);
                if (totalCreados < MAX_TOKENS) {
                    strcpy(tokensCreados[totalCreados++], token);
                }
                guardarHistorial();
                break;
            case 3:
                mostrarHistorial();
                break;
            case 0:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opción inválida\n");
        }
    } while(opcion != 0);

    return 0;
}

