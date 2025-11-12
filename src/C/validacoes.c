#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "validacoes.h"

int validar_email(const char *email) {
    if (email == NULL) return 0;
    
    int tem_arroba = 0;
    int tem_ponto = 0;
    int comprimento = strlen(email);
    
    if (comprimento < 5 || comprimento > 50) return 0;
    
    for (int i = 0; email[i]; i++) {
        if (email[i] == '@') {
            if (tem_arroba) return 0; // Mais de um @
            tem_arroba = 1;
        } else if (email[i] == '.') {
            if (i == 0 || i == comprimento - 1) return 0; // . no início ou fim
            tem_ponto = 1;
        } else if (!isalnum(email[i]) && email[i] != '_' && email[i] != '-' && email[i] != '+') {
            return 0; // Caractere inválido
        }
    }
    
    return tem_arroba && tem_ponto;
}

int validar_matricula(const char *matricula) {
    if (matricula == NULL) return 0;
    
    int comprimento = strlen(matricula);
    if (comprimento < 5 || comprimento > 15) return 0;
    
    for (int i = 0; matricula[i]; i++) {
        if (!isdigit(matricula[i])) return 0;
    }
    
    return 1;
}

int validar_nota(float nota) {
    return nota >= 0.0 && nota <= 10.0;
}

int validar_senha(const char *senha) {
    if (senha == NULL) return 0;
    
    int comprimento = strlen(senha);
    if (comprimento < 6 || comprimento > 20) return 0;
    
    int tem_maiuscula = 0;
    int tem_minuscula = 0;
    int tem_numero = 0;
    
    for (int i = 0; senha[i]; i++) {
        if (isupper(senha[i])) tem_maiuscula = 1;
        else if (islower(senha[i])) tem_minuscula = 1;
        else if (isdigit(senha[i])) tem_numero = 1;
    }
    
    return tem_maiuscula && tem_minuscula && tem_numero;
}