#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "autenticacao.h"

// Função para gerar hash simples (SHA256 em produção)
int gerar_hash_senha(const char *senha, char *hash_saida) {
    if (senha == NULL || hash_saida == NULL) return 0;
    
    // Hash simples para demonstração (substituir por SHA256)
    unsigned long hash = 5381;
    int c;
    const char *str = senha;
    
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    
    sprintf(hash_saida, "%lx", hash);
    return 1;
}

int autenticar_usuario(const char *usuario, const char *senha) {
    if (usuario == NULL || senha == NULL) return 0;
    
    FILE *arquivo = fopen("data/usuarios.dat", "rb");
    if (arquivo == NULL) return 0;
    
    Usuario user;
    char hash_calculado[MAX_HASH];
    gerar_hash_senha(senha, hash_calculado);
    
    while (fread(&user, sizeof(Usuario), 1, arquivo)) {
        if (user.ativo && strcmp(user.usuario, usuario) == 0) {
            if (strcmp(user.senha_hash, hash_calculado) == 0) {
                fclose(arquivo);
                return user.tipo; // Retorna o tipo de usuário
            }
        }
    }
    
    fclose(arquivo);
    return 0; // Autenticação falhou
}

int cadastrar_usuario(const char *usuario, const char *senha, int tipo) {
    if (usuario == NULL || senha == NULL) return 0;
    
    // Verificar se usuário já existe
    if (autenticar_usuario(usuario, "qualquer") > 0) {
        return 0; // Usuário já existe
    }
    
    FILE *arquivo = fopen("data/usuarios.dat", "ab");
    if (arquivo == NULL) return 0;
    
    Usuario novo_user;
    strncpy(novo_user.usuario, usuario, MAX_USUARIO - 1);
    gerar_hash_senha(senha, novo_user.senha_hash);
    novo_user.tipo = tipo;
    novo_user.ativo = 1;
    
    int resultado = fwrite(&novo_user, sizeof(Usuario), 1, arquivo);
    fclose(arquivo);
    
    return resultado;
}

int listar_usuarios() {
    FILE *arquivo = fopen("data/usuarios.dat", "rb");
    if (arquivo == NULL) {
        printf("Nenhum usuário cadastrado.\n");
        return 0;
    }
    
    Usuario user;
    printf("\n=== USUÁRIOS CADASTRADOS ===\n");
    while (fread(&user, sizeof(Usuario), 1, arquivo)) {
        if (user.ativo) {
            const char *tipo_str = "Desconhecido";
            switch(user.tipo) {
                case 1: tipo_str = "Admin"; break;
                case 2: tipo_str = "Professor"; break;
                case 3: tipo_str = "Aluno"; break;
            }
            printf("Usuário: %-15s Tipo: %-10s\n", user.usuario, tipo_str);
        }
    }
    
    fclose(arquivo);
    return 1;
}