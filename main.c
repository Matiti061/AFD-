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
