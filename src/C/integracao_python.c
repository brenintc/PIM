#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <process.h>  // Para Windows
#include "integracao_python.h"
#include "academico.h"
#include "autenticacao.h"

#define MAX_JSON_SIZE 4096

// Função para chamar scripts Python - VERSÃO CORRIGIDA
RespostaPython chamar_funcao_python(const char *funcao, const char *parametros) {
    RespostaPython resposta = {0, "", ""};
    
    // Criar arquivo temporário para comunicação
    char temp_file[256];
    sprintf(temp_file, "temp_python_output_%d.txt", _getpid());
    
    // Construir comando Python CORRIGIDO - use caminho absoluto
    char comando[1024];
    
    // CAMINHO ABSOLUTO para src/Python
    if (parametros && parametros[0] != '\0') {
        snprintf(comando, sizeof(comando), 
                 "python -c \"from integracao import %s; result = %s(%s); print(result if result else '')\"",
                 funcao, funcao, parametros, temp_file);
    } else {
        snprintf(comando, sizeof(comando), 
                 "cd ../Python && python -c \"from integracao import %s; result = %s(); print(result if result else '')\" > ../C/%s 2>&1",
                 funcao, funcao, temp_file);
    }
    
    printf("DEBUG: Executando comando: %s\n", comando);
    
    // Executar comando
    int result = system(comando);
    
    if (result == 0) {
        // Ler arquivo de saída
        FILE *output = fopen(temp_file, "r");
        if (output) {
            char buffer[MAX_JSON_SIZE];
            size_t bytes_read = fread(buffer, 1, sizeof(buffer) - 1, output);
            buffer[bytes_read] = '\0';
            
            printf("DEBUG: Saída do Python: %s\n", buffer);
            
            if (bytes_read > 0) {
                strncpy(resposta.dados, buffer, MAX_JSON_SIZE - 1);
                resposta.sucesso = 1;
                strcpy(resposta.mensagem, "Chamada Python executada com sucesso");
            }
            fclose(output);
        }
    } else {
        strcpy(resposta.mensagem, "Erro ao executar script Python");
    }
    
    // Limpar arquivo temporário
    remove(temp_file);
    
    return resposta;
}

// Função para exportar dados para JSON
int exportar_dados_para_json(const char *filename) {
    FILE *arquivo = fopen(filename, "w");
    if (!arquivo) return 0;
    
    fprintf(arquivo, "{\n");
    fprintf(arquivo, "  \"sistema\": \"Academico\",\n");
    fprintf(arquivo, "  \"timestamp\": %lld,\n", (long long)time(NULL));
    
    // Exportar usuários
    fprintf(arquivo, "  \"usuarios\": [\n");
    FILE *arquivo_usuarios = fopen("data/usuarios.dat", "rb");
    if (arquivo_usuarios) {
        Usuario user;
        int primeiro = 1;
        while (fread(&user, sizeof(Usuario), 1, arquivo_usuarios)) {
            if (user.ativo) {
                if (!primeiro) fprintf(arquivo, ",\n");
                fprintf(arquivo, "    {\n");
                fprintf(arquivo, "      \"usuario\": \"%s\",\n", user.usuario);
                fprintf(arquivo, "      \"tipo\": %d,\n", user.tipo);
                fprintf(arquivo, "      \"ativo\": %s\n", user.ativo ? "true" : "false");
                fprintf(arquivo, "    }");
                primeiro = 0;
            }
        }
        fclose(arquivo_usuarios);
    }
    fprintf(arquivo, "\n  ],\n");
    
    // Exportar turmas
    fprintf(arquivo, "  \"turmas\": [\n");
    FILE *arquivo_turmas = fopen("data/turmas.dat", "rb");
    if (arquivo_turmas) {
        Turma turma;
        int primeiro = 1;
        while (fread(&turma, sizeof(Turma), 1, arquivo_turmas)) {
            if (turma.ativo) {
                if (!primeiro) fprintf(arquivo, ",\n");
                fprintf(arquivo, "    {\n");
                fprintf(arquivo, "      \"id\": %d,\n", turma.id);
                fprintf(arquivo, "      \"codigo\": \"%s\",\n", turma.codigo);
                fprintf(arquivo, "      \"disciplina\": \"%s\",\n", turma.disciplina);
                fprintf(arquivo, "      \"vagas_total\": %d,\n", turma.vagas_total);
                fprintf(arquivo, "      \"vagas_ocupadas\": %d\n", turma.vagas_ocupadas);
                fprintf(arquivo, "    }");
                primeiro = 0;
            }
        }
        fclose(arquivo_turmas);
    }
    fprintf(arquivo, "\n  ]\n");
    
    fprintf(arquivo, "}\n");
    fclose(arquivo);
    
    printf("Dados exportados para: %s\n", filename);
    return 1;
}

// Função para processar análise de IA via Python
RespostaPython analisar_desempenho_ia(int turma_id) {
    char parametros[64];
    snprintf(parametros, sizeof(parametros), "%d", turma_id);
    return chamar_funcao_python("analisar_desempenho_turma", parametros);
}

// Função para gerar relatório com gráficos via Python
RespostaPython gerar_relatorio_graficos(int turma_id) {
    char parametros[64];
    snprintf(parametros, sizeof(parametros), "%d", turma_id);
    return chamar_funcao_python("gerar_relatorio_grafico", parametros);
}

// Função para obter recomendações de IA
RespostaPython obter_recomendacoes_ia(int aluno_id) {
    char parametros[64];
    snprintf(parametros, sizeof(parametros), "%d", aluno_id);
    return chamar_funcao_python("gerar_recomendacoes_aluno", parametros);
}

// Funções de conversão
char* converter_struct_para_json(const void *dados, int tipo_dados) {
    static char json[1024];
    json[0] = '\0';
    
    if (tipo_dados == TIPO_ALUNO) {
        Aluno *aluno = (Aluno*)dados;
        snprintf(json, sizeof(json),
                "{\"id\":%d,\"nome\":\"%s\",\"matricula\":\"%s\",\"turma_id\":%d}",
                aluno->id, aluno->nome, aluno->matricula, aluno->turma_id);
    }
    else if (tipo_dados == TIPO_TURMA) {
        Turma *turma = (Turma*)dados;
        snprintf(json, sizeof(json),
                "{\"id\":%d,\"codigo\":\"%s\",\"disciplina\":\"%s\",\"vagas_total\":%d,\"vagas_ocupadas\":%d}",
                turma->id, turma->codigo, turma->disciplina, turma->vagas_total, turma->vagas_ocupadas);
    }
    else if (tipo_dados == TIPO_USUARIO) {
        Usuario *user = (Usuario*)dados;
        snprintf(json, sizeof(json),
                "{\"usuario\":\"%s\",\"tipo\":%d,\"ativo\":%s}",
                user->usuario, user->tipo, user->ativo ? "true" : "false");
    }
    
    return json;
}

int inicializar_comunicacao_python() {
    return 1;
}

void* converter_json_para_struct(const char *json, int tipo_dados) {
    return NULL;
}

int importar_dados_de_json(const char *filename) {
    return 0;
}

int exportar_relatorio_turma(int turma_id, const char *filename) {
    printf("Iniciando exportação com IA para turma %d...\n", turma_id);
    
    // Primeiro, criar relatório simples
    FILE *arquivo = fopen(filename, "w");
    if (!arquivo) {
        printf("Erro ao criar arquivo %s\n", filename);
        return 0;
    }
    
    fprintf(arquivo, "Relatório da Turma ID: %d\n", turma_id);
    fprintf(arquivo, "---\n");
    fprintf(arquivo, "Relatório gerado pelo Sistema NexusLearn com IA\n\n");
    
    // Chamar análise de IA via Python
    RespostaPython analise = analisar_desempenho_ia(turma_id);
    
    if (analise.sucesso) {
        fprintf(arquivo, "✅ ANÁLISE DE IA CONCLUÍDA:\n");
        fprintf(arquivo, "%s\n\n", analise.dados);
        printf("✅ Análise de IA incluída no relatório!\n");
        
        // Também gerar gráficos
        RespostaPython graficos = gerar_relatorio_graficos(turma_id);
        if (graficos.sucesso) {
            fprintf(arquivo, "✅ GRÁFICOS GERADOS:\n");
            fprintf(arquivo, "%s\n", graficos.dados);
        }
    } else {
        fprintf(arquivo, "❌ Análise de IA não disponível: %s\n\n", analise.mensagem);
        printf("❌ Análise de IA falhou: %s\n", analise.mensagem);
    }
    
    fclose(arquivo);
    printf("Relatório completo salvo em: %s\n", filename);
    return 1;
}