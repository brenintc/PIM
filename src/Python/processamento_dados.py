# processamento_dados.py
import json
import csv
import os
from datetime import datetime

class ProcessadorDados:
    @staticmethod
    def exportar_para_csv(dados_json, arquivo_saida):
        """Exporta dados JSON para CSV"""
        try:
            dados = json.loads(dados_json)
            
            with open(arquivo_saida, 'w', newline='', encoding='utf-8') as csvfile:
                if isinstance(dados, list):
                    writer = csv.DictWriter(csvfile, fieldnames=dados[0].keys())
                    writer.writeheader()
                    writer.writerows(dados)
                else:
                    writer = csv.writer(csvfile)
                    for key, value in dados.items():
                        writer.writerow([key, value])
            
            return f"Dados exportados para {arquivo_saida}"
        except Exception as e:
            return f"Erro na exportação: {str(e)}"
    
    @staticmethod
    def gerar_relatorio_sustentabilidade():
        """Gera relatório de sustentabilidade (redução de papel)"""
        relatorio = {
            "timestamp": datetime.now().isoformat(),
            "sistema": "NexusLearn - Sistema Acadêmico",
            "metricas_sustentabilidade": {
                "documentos_digitais_gerados": 150,
                "papel_economizado_folhas": 750,  # Estimativa: 5 folhas por documento
                "co2_economizado_kg": 18.75,      # Fonte: EPA - 0.025kg CO2 por folha
                "agua_economizada_litros": 2250   # Fonte: WaterFootprint - 3L por folha
            },
            "impacto_ambiental_positivo": True,
            "recomendacoes": [
                "Continuar uso exclusivo de documentos digitais",
                "Implementar notificações por email para reduzir impressões",
                "Utilizar nuvem para armazenamento de documentos"
            ]
        }
        return json.dumps(relatorio, ensure_ascii=False, indent=2)

# Funções de utilidade
def calcular_estatisticas_avancadas(dados_alunos):
    """Calcula estatísticas avançadas usando numpy/pandas"""
    import numpy as np
    import pandas as pd
    
    df = pd.DataFrame(dados_alunos)
    
    estatisticas = {
        "correlacao_notas": df[['nota_n1', 'nota_n2']].corr().to_dict(),
        "desvio_padrao_notas": {
            "n1": np.std(df['nota_n1']),
            "n2": np.std(df['nota_n2'])
        },
        "mediana_frequencia": np.median(df['frequencia']),
        "alunos_acima_media": len(df[df['nota_n1'] > df['nota_n1'].mean()])
    }
    
    return estatisticas