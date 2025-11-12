#ifndef AUTENTICACAO_H
#define AUTENTICACAO_H

#define MAX_USUARIO 30
#define MAX_SENHA 64
#define MAX_HASH 65

typedef struct {
    char usuario[MAX_USUARIO];
    char senha_hash[MAX_HASH];
    int tipo; // 1=Admin, 2=Professor, 3=Aluno
    int ativo;
} Usuario;

// Funções de autenticação
int autenticar_usuario(const char *usuario, const char *senha);
int cadastrar_usuario(const char *usuario, const char *senha, int tipo);
int gerar_hash_senha(const char *senha, char *hash_saida);
int verificar_senha(const char *senha, const char *hash);
int listar_usuarios();

#endif