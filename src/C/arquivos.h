#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "academico.h"

// Funções de manipulação de arquivos
int inicializar_sistema();
int backup_dados();
int carregar_dados();
int exportar_relatorio_turma(int turma_id, const char *filename);
int importar_alunos_csv(const char *filename);

#endif