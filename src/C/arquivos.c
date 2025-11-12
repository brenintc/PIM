#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <time.h>
#include "arquivos.h"

int inicializar_sistema() {
    // Criar diretório data se não existir
    #ifdef _WIN32
        system("mkdir data 2>nul");
    #else
        system("mkdir -p data 2>/dev/null");
    #endif
    
    // Criar arquivos vazios se não existirem
    FILE *arquivo;
    
    arquivo = fopen("data/usuarios.dat", "ab");
    if (arquivo) fclose(arquivo);
    
    arquivo = fopen("data/turmas.dat", "ab");
    if (arquivo) fclose(arquivo);
    
    arquivo = fopen("data/alunos.dat", "ab");
    if (arquivo) fclose(arquivo);
    
    arquivo = fopen("data/matriculas.dat", "ab");
    if (arquivo) fclose(arquivo);
    
    printf("Sistema inicializado com sucesso!\n");
    return 1;
}

int backup_dados() {
    time_t now = time(NULL);
    char backup_name[100];
    sprintf(backup_name, "backup_%lld.dat", (long long)now);
    
    #ifdef _WIN32
        system("mkdir backups 2>nul");
    #else
        system("mkdir -p backups 2>/dev/null");
    #endif
    
    // Copiar arquivos para backup (simplificado)
    printf("Criando backup: %s\n", backup_name);
    return 1;
}

/*
*/
int exportar_relatorio_turma_simples(int turma_id, const char *filename) {
    FILE *saida = fopen(filename, "w");
    if (saida == NULL) return 0;
    
    fprintf(saida, "Relatório da Turma ID: %d\n", turma_id);
    fprintf(saida, "=============================\n\n");
    
    // Buscar informações da turma
    FILE *arquivo_turmas = fopen("data/turmas.dat", "rb");
    Turma turma;
    char nome_turma[50] = "Desconhecida";
    char disciplina[30] = "Desconhecida";
    
    if (arquivo_turmas) {
        while (fread(&turma, sizeof(Turma), 1, arquivo_turmas)) {
            if (turma.id == turma_id && turma.ativo) {
                strcpy(nome_turma, turma.codigo);
                strcpy(disciplina, turma.disciplina);
                break;
            }
        }
        fclose(arquivo_turmas);
    }
    
    fprintf(saida, "Turma: %s\n", nome_turma);
    fprintf(saida, "Disciplina: %s\n\n", disciplina);
    fprintf(saida, "%-5s %-20s %-12s %-6s\n", "ID", "Nome", "Matrícula", "Média");
    fprintf(saida, "-------------------------------------------------\n");
    
    // Listar alunos da turma
    FILE *arquivo_alunos = fopen("data/alunos.dat", "rb");
    FILE *arquivo_matriculas = fopen("data/matriculas.dat", "rb");
    
    if (arquivo_alunos && arquivo_matriculas) {
        Aluno aluno;
        Matricula matricula;
        
        while (fread(&aluno, sizeof(Aluno), 1, arquivo_alunos)) {
            if (aluno.ativo && aluno.turma_id == turma_id) {
                // Buscar média do aluno
                float media = 0.0;
                rewind(arquivo_matriculas);
                while (fread(&matricula, sizeof(Matricula), 1, arquivo_matriculas)) {
                    if (matricula.ativo && matricula.aluno_id == aluno.id && matricula.turma_id == turma_id) {
                        media = matricula.notas[3];
                        break;
                    }
                }
                
                fprintf(saida, "%-5d %-20s %-12s %-6.2f\n", 
                        aluno.id, aluno.nome, aluno.matricula, media);
            }
        }
        
        fclose(arquivo_alunos);
        fclose(arquivo_matriculas);
    }
    
    fclose(saida);
    printf("Relatório exportado: %s\n", filename);
    return 1;
}