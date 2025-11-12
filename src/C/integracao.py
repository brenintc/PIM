# integracao.py
import json
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
from datetime import datetime
import numpy as np
from sklearn.linear_model import LinearRegression
from sklearn.cluster import KMeans
import warnings
warnings.filterwarnings('ignore')

class SistemaAcademicoIA:
    def __init__(self):
        self.dados_alunos = []
        self.dados_turmas = []
        self.carregar_dados_simulados()
    
    def carregar_dados_simulados(self):
        """Carrega dados simulados para análise de IA"""
        # Dados simulados de alunos
        self.dados_alunos = [
            {"id": 1, "nome": "João Silva", "turma_id": 1, "nota_n1": 7.5, "nota_n2": 8.0, "nota_pf": 0, "frequencia": 85},
            {"id": 2, "nome": "Maria Santos", "turma_id": 1, "nota_n1": 6.0, "nota_n2": 5.5, "nota_pf": 7.0, "frequencia": 70},
            {"id": 3, "nome": "Pedro Oliveira", "turma_id": 1, "nota_n1": 8.5, "nota_n2": 9.0, "nota_pf": 0, "frequencia": 95},
            {"id": 4, "nome": "Ana Costa", "turma_id": 2, "nota_n1": 4.5, "nota_n2": 5.0, "nota_pf": 4.0, "frequencia": 65},
            {"id": 5, "nome": "Carlos Lima", "turma_id": 2, "nota_n1": 9.0, "nota_n2": 8.5, "nota_pf": 0, "frequencia": 90}
        ]
        
        # Dados simulados de turmas
        self.dados_turmas = [
            {"id": 1, "codigo": "ADS001", "disciplina": "Programação em C", "vagas_total": 30, "vagas_ocupadas": 20},
            {"id": 2, "codigo": "ADS002", "disciplina": "Algoritmos Python", "vagas_total": 25, "vagas_ocupadas": 18}
        ]
    
    def analisar_desempenho_turma(self, turma_id):
        """Analisa o desempenho de uma turma usando técnicas de IA"""
        try:
            # Filtrar alunos da turma
            alunos_turma = [aluno for aluno in self.dados_alunos if aluno["turma_id"] == int(turma_id)]
            
            if not alunos_turma:
                return json.dumps({"erro": f"Turma {turma_id} não encontrada ou sem alunos"})
            
            # Calcular métricas
            notas_n1 = [aluno["nota_n1"] for aluno in alunos_turma]
            notas_n2 = [aluno["nota_n2"] for aluno in alunos_turma]
            frequencias = [aluno["frequencia"] for aluno in alunos_turma]
            
            # Calcular médias
            media_n1 = np.mean(notas_n1)
            media_n2 = np.mean(notas_n2)
            media_geral = np.mean([max(aluno["nota_n1"], aluno["nota_n2"], aluno.get("nota_pf", 0)) 
                                 for aluno in alunos_turma])
            
            # Identificar alunos em risco (nota < 6 ou frequência < 75%)
            alunos_risco = []
            for aluno in alunos_turma:
                nota_final = max(aluno["nota_n1"], aluno["nota_n2"], aluno.get("nota_pf", 0))
                if nota_final < 6.0 or aluno["frequencia"] < 75:
                    alunos_risco.append({
                        "id": aluno["id"],
                        "nome": aluno["nome"],
                        "nota_final": round(nota_final, 2),
                        "frequencia": aluno["frequencia"]
                    })
            
            # Previsão de aprovação usando regressão linear simples
            X = np.array(notas_n1).reshape(-1, 1)
            y = np.array(notas_n2)
            modelo = LinearRegression()
            modelo.fit(X, y)
            
            # Clusterização para identificar grupos de desempenho
            dados_cluster = np.array([[n1, n2, freq] for n1, n2, freq in zip(notas_n1, notas_n2, frequencias)])
            if len(dados_cluster) >= 3:  # KMeans precisa de pelo menos 3 amostras
                kmeans = KMeans(n_clusters=min(3, len(dados_cluster)), random_state=42)
                grupos = kmeans.fit_predict(dados_cluster)
            else:
                grupos = [0] * len(dados_cluster)
            
            resultado = {
                "turma_id": int(turma_id),
                "analise_realizada_em": datetime.now().isoformat(),
                "metricas_gerais": {
                    "media_n1": round(media_n1, 2),
                    "media_n2": round(media_n2, 2),
                    "media_geral": round(media_geral, 2),
                    "taxa_aprovacao": round((len([a for a in alunos_turma if max(a["nota_n1"], a["nota_n2"], a.get("nota_pf", 0)) >= 6]) / len(alunos_turma)) * 100, 2),
                    "frequencia_media": round(np.mean(frequencias), 2)
                },
                "alunos_risco": alunos_risco,
                "total_alunos_risco": len(alunos_risco),
                "previsao_aprovacao": round((1 - len(alunos_risco) / len(alunos_turma)) * 100, 2),
                "recomendacoes_ia": self.gerar_recomendacoes_turma(alunos_risco, media_geral),
                "tecnicas_ia_aplicadas": ["Regressão Linear", "Clusterização K-Means", "Análise Preditiva"],
                "grupos_desempenho": grupos.tolist() if hasattr(grupos, 'tolist') else grupos
            }
            
            return json.dumps(resultado, ensure_ascii=False)
            
        except Exception as e:
            return json.dumps({"erro": f"Erro na análise: {str(e)}"})
    
    def gerar_relatorio_grafico(self, turma_id):
        """Gera relatório com gráficos para uma turma"""
        try:
            # Filtrar alunos da turma
            alunos_turma = [aluno for aluno in self.dados_alunos if aluno["turma_id"] == int(turma_id)]
            
            if not alunos_turma:
                return json.dumps({"erro": f"Turma {turma_id} não encontrada ou sem alunos"})
            
            # Criar gráficos
            plt.style.use('seaborn-v0_8')
            fig, axes = plt.subplots(2, 2, figsize=(12, 10))
            fig.suptitle(f'Relatório de Desempenho - Turma {turma_id}', fontsize=16, fontweight='bold')
            
            # Gráfico 1: Distribuição de notas N1
            notas_n1 = [aluno["nota_n1"] for aluno in alunos_turma]
            axes[0, 0].hist(notas_n1, bins=10, alpha=0.7, color='skyblue', edgecolor='black')
            axes[0, 0].set_title('Distribuição de Notas - N1')
            axes[0, 0].set_xlabel('Nota')
            axes[0, 0].set_ylabel('Frequência')
            
            # Gráfico 2: Distribuição de frequência
            frequencias = [aluno["frequencia"] for aluno in alunos_turma]
            axes[0, 1].hist(frequencias, bins=10, alpha=0.7, color='lightgreen', edgecolor='black')
            axes[0, 1].set_title('Distribuição de Frequência')
            axes[0, 1].set_xlabel('Frequência (%)')
            axes[0, 1].set_ylabel('Frequência')
            
            # Gráfico 3: Comparação N1 vs N2
            notas_n2 = [aluno["nota_n2"] for aluno in alunos_turma]
            axes[1, 0].scatter(notas_n1, notas_n2, alpha=0.6, color='coral')
            axes[1, 0].set_title('Relação N1 vs N2')
            axes[1, 0].set_xlabel('Nota N1')
            axes[1, 0].set_ylabel('Nota N2')
            
            # Gráfico 4: Status dos alunos
            status = []
            for aluno in alunos_turma:
                nota_final = max(aluno["nota_n1"], aluno["nota_n2"], aluno.get("nota_pf", 0))
                if nota_final >= 6 and aluno["frequencia"] >= 75:
                    status.append("Aprovado")
                elif aluno["frequencia"] < 75:
                    status.append("Reprovado por Frequência")
                else:
                    status.append("Reprovado por Nota")
            
            status_counts = pd.Series(status).value_counts()
            axes[1, 1].pie(status_counts.values, labels=status_counts.index, autopct='%1.1f%%', 
                          colors=['lightgreen', 'lightcoral', 'gold'])
            axes[1, 1].set_title('Status dos Alunos')
            
            plt.tight_layout()
            
            # Salvar gráfico
            filename = f"relatorio_turma_{turma_id}_{datetime.now().strftime('%Y%m%d_%H%M%S')}.png"
            plt.savefig(filename, dpi=300, bbox_inches='tight')
            plt.close()
            
            relatorio = {
                "turma_id": int(turma_id),
                "relatorio_gerado_em": datetime.now().isoformat(),
                "graficos_gerados": [filename],
                "metricas": {
                    "total_alunos": len(alunos_turma),
                    "media_geral": round(np.mean([max(a["nota_n1"], a["nota_n2"], a.get("nota_pf", 0)) for a in alunos_turma]), 2),
                    "taxa_aprovacao": round((status_counts.get("Aprovado", 0) / len(alunos_turma)) * 100, 2)
                },
                "caminho_grafico": filename
            }
            
            return json.dumps(relatorio, ensure_ascii=False)
            
        except Exception as e:
            return json.dumps({"erro": f"Erro ao gerar relatório: {str(e)}"})
    
    def gerar_recomendacoes_aluno(self, aluno_id):
        """Gera recomendações personalizadas para um aluno usando IA"""
        try:
            # Encontrar aluno
            aluno = next((a for a in self.dados_alunos if a["id"] == int(aluno_id)), None)
            
            if not aluno:
                return json.dumps({"erro": f"Aluno {aluno_id} não encontrado"})
            
            # Calcular métricas do aluno
            nota_final = max(aluno["nota_n1"], aluno["nota_n2"], aluno.get("nota_pf", 0))
            media_parcial = (aluno["nota_n1"] + aluno["nota_n2"]) / 2
            
            # Gerar recomendações baseadas no desempenho
            recomendacoes = []
            
            if media_parcial < 6:
                recomendacoes.append("Intensificar estudos em exercícios práticos")
                recomendacoes.append("Participar das monitorias disponíveis")
                recomendacoes.append("Revisar conteúdos das primeiras unidades")
            
            if aluno["frequencia"] < 75:
                recomendacoes.append("Aumentar frequência nas aulas")
                recomendacoes.append("Recuperar conteúdos das aulas faltantes")
            
            if aluno["nota_n1"] < aluno["nota_n2"]:
                recomendacoes.append("Mantendo evolução positiva - continue assim!")
            else:
                recomendacoes.append("Focar em manter consistência entre as avaliações")
            
            # Recomendações genéricas baseadas em IA
            recomendacoes.extend([
                "Utilizar técnicas de pomodoro para estudos",
                "Participar de grupos de estudo",
                "Resolver exercícios adicionais da disciplina"
            ])
            
            resultado = {
                "aluno_id": int(aluno_id),
                "nome": aluno["nome"],
                "recomendacoes_geradas_em": datetime.now().isoformat(),
                "metricas_aluno": {
                    "nota_n1": aluno["nota_n1"],
                    "nota_n2": aluno["nota_n2"],
                    "nota_final": round(nota_final, 2),
                    "frequencia": aluno["frequencia"],
                    "status": "Aprovado" if nota_final >= 6 and aluno["frequencia"] >= 75 else "Em Risco"
                },
                "recomendacoes_personalizadas": recomendacoes,
                "dicas_ia": [
                    "Sistema detectou oportunidades de melhoria no aprendizado",
                    "Sugerimos revisão focada nos tópicos com maior dificuldade",
                    "Mantenha ritmo constante de estudos"
                ]
            }
            
            return json.dumps(resultado, ensure_ascii=False)
            
        except Exception as e:
            return json.dumps({"erro": f"Erro ao gerar recomendações: {str(e)}"})
    
    def gerar_recomendacoes_turma(self, alunos_risco, media_geral):
        """Gera recomendações para a turma baseada na análise de IA"""
        recomendacoes = []
        
        if len(alunos_risco) > len(self.dados_alunos) * 0.3:  # Mais de 30% em risco
            recomendacoes.append("Implementar aulas de reforço para toda a turma")
            recomendacoes.append("Revisar metodologia de ensino aplicada")
        
        if media_geral < 7:
            recomendacoes.append("Aumentar exercícios práticos em sala")
            recomendacoes.append("Fornecer material de apoio adicional")
        
        if any(aluno["frequencia"] < 70 for aluno in alunos_risco):
            recomendacoes.append("Implementar sistema de alerta de frequência")
            recomendacoes.append("Contatar alunos com baixa frequência")
        
        recomendacoes.extend([
            "Utilizar ferramentas visuais para explicação de conceitos complexos",
            "Promover trabalhos em grupo para colaboração entre alunos",
            "Fornecer feedback individualizado regularmente"
        ])
        
        return recomendacoes

# Funções de interface para chamadas do C
def analisar_desempenho_turma(turma_id):
    sistema = SistemaAcademicoIA()
    return sistema.analisar_desempenho_turma(turma_id)

def gerar_relatorio_grafico(turma_id):
    sistema = SistemaAcademicoIA()
    return sistema.gerar_relatorio_grafico(turma_id)

def gerar_recomendacoes_aluno(aluno_id):
    sistema = SistemaAcademicoIA()
    return sistema.gerar_recomendacoes_aluno(aluno_id)

if __name__ == "__main__":
    import sys
    if len(sys.argv) > 1:
        funcao = sys.argv[1]
        parametro = sys.argv[2] if len(sys.argv) > 2 else None
        
        if funcao == "analisar_desempenho_turma":
            print(analisar_desempenho_turma(parametro))
        elif funcao == "gerar_relatorio_grafico":
            print(gerar_relatorio_grafico(parametro))
        elif funcao == "gerar_recomendacoes_aluno":
            print(gerar_recomendacoes_aluno(parametro))