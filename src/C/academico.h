#ifndef ACADEMICO_H
#define ACADEMICO_H

#define MAX_NOME 50
#define MAX_DISCIPLINA 30
#define MAX_TURMA 10

typedef struct {
    int id;
    char nome[MAX_NOME];
    char matricula[15];
    int turma_id;
    int ativo;
} Aluno;

typedef struct {
    int id;
    char codigo[MAX_TURMA];
    char disciplina[MAX_DISCIPLINA];
    int professor_id;
    int vagas_total;
    int vagas_ocupadas;
    int ativo;
} Turma;

typedef struct {
    int aluno_id;
    int turma_id;
    float notas[4]; // N1, N2, Prova Final, Média
    int frequencia[60]; // Presenças por aula (0=ausente, 1=presente)
    int total_aulas;
    int ativo;
} Matricula;

// Funções de gestão acadêmica
int cadastrar_turma(const char *codigo, const char *disciplina, int professor_id, int vagas);
int cadastrar_aluno(const char *nome, const char *matricula, int turma_id);
int matricular_aluno(int aluno_id, int turma_id);
int lancar_nota(int aluno_id, int turma_id, float nota, int indice_nota);
int registrar_frequencia(int aluno_id, int turma_id, int aula_dia, int presente);
float calcular_media_aluno(int aluno_id, int turma_id);
int listar_turmas();
int listar_alunos_turma(int turma_id);

#endif