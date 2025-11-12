#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "academico.h"

// Contadores para IDs automáticos
int proximo_id_turma = 1;
int proximo_id_aluno = 1;

int cadastrar_turma(const char *codigo, const char *disciplina, int professor_id, int vagas) {
    FILE *arquivo = fopen("data/turmas.dat", "ab");
    if (arquivo == NULL) return 0;
    
    Turma nova_turma;
    nova_turma.id = proximo_id_turma++;
    strncpy(nova_turma.codigo, codigo, MAX_TURMA - 1);
    strncpy(nova_turma.disciplina, disciplina, MAX_DISCIPLINA - 1);
    nova_turma.professor_id = professor_id;
    nova_turma.vagas_total = vagas;
    nova_turma.vagas_ocupadas = 0;
    nova_turma.ativo = 1;
    
    int resultado = fwrite(&nova_turma, sizeof(Turma), 1, arquivo);
    fclose(arquivo);
    
    return resultado ? nova_turma.id : 0;
}

int cadastrar_aluno(const char *nome, const char *matricula, int turma_id) {
    FILE *arquivo = fopen("data/alunos.dat", "ab");
    if (arquivo == NULL) return 0;
    
    Aluno novo_aluno;
    novo_aluno.id = proximo_id_aluno++;
    strncpy(novo_aluno.nome, nome, MAX_NOME - 1);
    strncpy(novo_aluno.matricula, matricula, 14);
    novo_aluno.turma_id = turma_id;
    novo_aluno.ativo = 1;
    
    int resultado = fwrite(&novo_aluno, sizeof(Aluno), 1, arquivo);
    fclose(arquivo);
    
    // Matricular automaticamente na turma
    if (resultado) {
        matricular_aluno(novo_aluno.id, turma_id);
    }
    
    return resultado ? novo_aluno.id : 0;
}

int matricular_aluno(int aluno_id, int turma_id) {
    FILE *arquivo = fopen("data/matriculas.dat", "ab");
    if (arquivo == NULL) return 0;
    
    Matricula nova_matricula;
    nova_matricula.aluno_id = aluno_id;
    nova_matricula.turma_id = turma_id;
    
    // Inicializar notas e frequência
    for (int i = 0; i < 4; i++) {
        nova_matricula.notas[i] = 0.0;
    }
    for (int i = 0; i < 60; i++) {
        nova_matricula.frequencia[i] = 0;
    }
    nova_matricula.total_aulas = 0;
    nova_matricula.ativo = 1;
    
    int resultado = fwrite(&nova_matricula, sizeof(Matricula), 1, arquivo);
    fclose(arquivo);
    
    return resultado;
}

int lancar_nota(int aluno_id, int turma_id, float nota, int indice_nota) {
    if (indice_nota < 0 || indice_nota > 2) return 0; // N1, N2, PF
    
    FILE *arquivo = fopen("data/matriculas.dat", "r+b");
    if (arquivo == NULL) return 0;
    
    Matricula matricula;
    int encontrou = 0;
    
    while (fread(&matricula, sizeof(Matricula), 1, arquivo) && !encontrou) {
        if (matricula.ativo && matricula.aluno_id == aluno_id && matricula.turma_id == turma_id) {
            matricula.notas[indice_nota] = nota;
            // Recalcular média
            matricula.notas[3] = (matricula.notas[0] + matricula.notas[1]) / 2.0;
            if (matricula.notas[3] < 7.0 && matricula.notas[2] > 0) {
                matricula.notas[3] = (matricula.notas[3] + matricula.notas[2]) / 2.0;
            }
            
            fseek(arquivo, -(long)sizeof(Matricula), SEEK_CUR);
            fwrite(&matricula, sizeof(Matricula), 1, arquivo);
            encontrou = 1;
        }
    }
    
    fclose(arquivo);
    return encontrou;
}

float calcular_media_aluno(int aluno_id, int turma_id) {
    FILE *arquivo = fopen("data/matriculas.dat", "rb");
    if (arquivo == NULL) return -1.0;
    
    Matricula matricula;
    float media = -1.0;
    
    while (fread(&matricula, sizeof(Matricula), 1, arquivo)) {
        if (matricula.ativo && matricula.aluno_id == aluno_id && matricula.turma_id == turma_id) {
            media = matricula.notas[3]; // Média já calculada
            break;
        }
    }
    
    fclose(arquivo);
    return media;
}

int listar_turmas() {
    FILE *arquivo = fopen("data/turmas.dat", "rb");
    if (arquivo == NULL) {
        printf("Nenhuma turma cadastrada.\n");
        return 0;
    }
    
    Turma turma;
    printf("\n=== TURMAS CADASTRADAS ===\n");
    while (fread(&turma, sizeof(Turma), 1, arquivo)) {
        if (turma.ativo) {
            printf("ID: %-3d Código: %-10s Disciplina: %-20s Vagas: %d/%d\n",
                   turma.id, turma.codigo, turma.disciplina,
                   turma.vagas_ocupadas, turma.vagas_total);
        }
    }
    
    fclose(arquivo);
    return 1;
}