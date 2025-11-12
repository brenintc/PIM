#ifndef INTEGRACAO_PYTHON_H
#define INTEGRACAO_PYTHON_H

#include "academico.h"
#include "autenticacao.h"

#define MAX_JSON_SIZE 4096

// Estruturas para troca de dados com Python
typedef struct {
    int sucesso;
    char mensagem[256];
    char dados[MAX_JSON_SIZE];
} RespostaPython;

// Funções de integração
int inicializar_comunicacao_python();
RespostaPython chamar_funcao_python(const char *funcao, const char *parametros);
int exportar_dados_para_json(const char *filename);
int importar_dados_de_json(const char *filename);
char* converter_struct_para_json(const void *dados, int tipo_dados);
void* converter_json_para_struct(const char *json, int tipo_dados);

RespostaPython analisar_desempenho_ia(int turma_id);
RespostaPython gerar_relatorio_graficos(int turma_id);
RespostaPython obter_recomendacoes_ia(int aluno_id);
int exportar_relatorio_turma(int turma_id, const char *filename);
int exportar_relatorio_turma_simples(int turma_id, const char *filename);

// Tipos de dados para conversão
#define TIPO_ALUNO 1
#define TIPO_TURMA 2
#define TIPO_USUARIO 3
#define TIPO_MATRICULA 4

#endif