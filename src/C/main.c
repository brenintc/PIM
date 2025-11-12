#include <stdio.h>
#include <stdlib.h>
#include "autenticacao.h"
#include "academico.h"
#include "arquivos.h"
#include "validacoes.h"
#include "integracao_python.h"  // ADICIONAR ESTE INCLUDE

// Declarar as funções que usaremos
int exportar_relatorio_turma_simples(int turma_id, const char *filename);

void menu_principal();
void menu_admin();
void menu_professor();
void menu_aluno();

int main() {
    printf("=== SISTEMA ACADÊMICO NEXUSLEARN ===\n");
    
    // Inicializar sistema
    if (!inicializar_sistema()) {
        printf("Erro ao inicializar sistema!\n");
        return 1;
    }
    
    // Criar usuário admin padrão se não existir
    if (!autenticar_usuario("admin", "admin123")) {
        cadastrar_usuario("admin", "admin123", 1);
        printf("Usuário admin criado (senha: admin123)\n");
    }
    
    menu_principal();
    return 0;
}

void menu_principal() {
    int opcao;
    char usuario[30];
    char senha[30];
    
    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Login\n");
        printf("2. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                printf("Usuário: ");
                scanf("%29s", usuario);
                printf("Senha: ");
                scanf("%29s", senha);
                
                int tipo_usuario = autenticar_usuario(usuario, senha);
                if (tipo_usuario > 0) {
                    printf("Login bem-sucedido! ");
                    
                    switch(tipo_usuario) {
                        case 1:
                            printf("Tipo: Administrador\n");
                            menu_admin();
                            break;
                        case 2:
                            printf("Tipo: Professor\n");
                            menu_professor();
                            break;
                        case 3:
                            printf("Tipo: Aluno\n");
                            menu_aluno();
                            break;
                    }
                } else {
                    printf("Usuário ou senha inválidos!\n");
                }
                break;
                
            case 2:
                printf("Saindo do sistema...\n");
                break;
                
            default:
                printf("Opção inválida!\n");
        }
    } while (opcao != 2);
}

void menu_admin() {
    int opcao;
    do {
        printf("\n=== MENU ADMINISTRADOR ===\n");
        printf("1. Listar Usuários\n");
        printf("2. Cadastrar Professor\n");
        printf("3. Cadastrar Turma\n");
        printf("4. Listar Turmas\n");
        printf("5. Exportar Relatório Simples\n");
        printf("6. Análise com IA\n");
        printf("7. Voltar\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                listar_usuarios();
                break;
            case 2:
                {
                    char usuario[30], senha[30];
                    printf("Usuário: "); scanf("%29s", usuario);
                    printf("Senha: "); scanf("%29s", senha);
                    if (cadastrar_usuario(usuario, senha, 2)) {
                        printf("Professor cadastrado com sucesso!\n");
                    } else {
                        printf("Erro ao cadastrar professor!\n");
                    }
                }
                break;
            case 3:
                {
                    char codigo[10], disciplina[30];
                    int vagas;
                    printf("Código turma: "); scanf("%9s", codigo);
                    printf("Disciplina: "); scanf("%29s", disciplina);
                    printf("Vagas: "); scanf("%d", &vagas);
                    if (cadastrar_turma(codigo, disciplina, 1, vagas)) {
                        printf("Turma cadastrada com sucesso!\n");
                    } else {
                        printf("Erro ao cadastrar turma!\n");
                    }
                }
                break;
            case 4:
                listar_turmas();
                break;
            case 5:
                {
                    int turma_id;
                    printf("ID da turma: "); 
                    scanf("%d", &turma_id);
                    exportar_relatorio_turma_simples(turma_id, "relatorio_turma.txt");
                }
                break;
            case 6:  // ANÁLISE COM IA
                {
                    int turma_id;
                    printf("ID da turma para análise com IA: "); 
                    scanf("%d", &turma_id);
                    
                    printf("\n🔮 INICIANDO ANÁLISE COM INTELIGÊNCIA ARTIFICIAL...\n");
                    
                    // Análise de desempenho
                    RespostaPython analise = analisar_desempenho_ia(turma_id);
                    if (analise.sucesso) {
                        printf("✅ ANÁLISE DE DESEMPENHO CONCLUÍDA!\n");
                        printf("Dados: %s\n\n", analise.dados);
                    } else {
                        printf("❌ Erro na análise: %s\n", analise.mensagem);
                    }
                    
                    // Geração de gráficos
                    RespostaPython graficos = gerar_relatorio_graficos(turma_id);
                    if (graficos.sucesso) {
                        printf("✅ GRÁFICOS GERADOS COM SUCESSO!\n");
                        printf("Arquivo: %s\n\n", graficos.dados);
                    } else {
                        printf("❌ Erro nos gráficos: %s\n", graficos.mensagem);
                    }
                    
                    // Exportar dados completos
                    char json_filename[100];
                    snprintf(json_filename, sizeof(json_filename), "relatorio_ia_turma_%d.json", turma_id);
                    if (exportar_dados_para_json(json_filename)) {
                        printf("✅ DADOS EXPORTADOS PARA: %s\n", json_filename);
                    } else {
                        printf("❌ Erro ao exportar dados\n");
                    }
                    
                    printf("\n🎯 ANÁLISE COM IA FINALIZADA!\n");
                }
                break;
            case 7:
                printf("Voltando ao menu principal...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }
    } while (opcao != 7);
}

void menu_professor() {
    int opcao;
    do {
        printf("\n=== MENU PROFESSOR ===\n");
        printf("1. Cadastrar Aluno\n");
        printf("2. Listar Alunos\n");
        printf("3. Lançar Notas\n");
        printf("4. Voltar\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                {
                    char nome[50], matricula[15];
                    int turma_id;
                    printf("Nome: "); scanf(" %[^\n]", nome);
                    printf("Matrícula: "); scanf("%14s", matricula);
                    printf("ID Turma: "); scanf("%d", &turma_id);
                    if (cadastrar_aluno(nome, matricula, turma_id)) {
                        printf("Aluno cadastrado com sucesso!\n");
                    } else {
                        printf("Erro ao cadastrar aluno!\n");
                    }
                }
                break;
            case 2:
                {
                    int turma_id;
                    printf("ID Turma: "); scanf("%d", &turma_id);
                    // listar_alunos_turma(turma_id); // Implementar esta função
                    printf("Funcionalidade em desenvolvimento...\n");
                }
                break;
            case 3:
                {
                    int aluno_id, turma_id, tipo_nota;
                    float nota;
                    printf("ID Aluno: "); scanf("%d", &aluno_id);
                    printf("ID Turma: "); scanf("%d", &turma_id);
                    printf("Tipo nota (0=N1, 1=N2, 2=PF): "); scanf("%d", &tipo_nota);
                    printf("Nota: "); scanf("%f", &nota);
                    if (lancar_nota(aluno_id, turma_id, nota, tipo_nota)) {
                        printf("Nota lançada com sucesso!\n");
                    } else {
                        printf("Erro ao lançar nota!\n");
                    }
                }
                break;
            case 4:
                printf("Voltando ao menu principal...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }
    } while (opcao != 4);
}

void menu_aluno() {
    printf("\n=== MENU ALUNO ===\n");
    printf("Funcionalidades para alunos...\n");
    printf("Em desenvolvimento...\n");
}
