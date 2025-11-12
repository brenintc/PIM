import sys
import os
import subprocess
import json

# Adicionar src/Python ao path
project_src = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', 'src', 'Python'))
if project_src not in sys.path:
    sys.path.insert(0, project_src)

try:
    from integracao import SistemaAcademicoIAs
except Exception as e:
    raise ImportError(f"Não foi possível importar 'integracao' a partir de {project_src}: {e}")

def test_sistema_ia():
    """Testa as funcionalidades de IA do sistema"""
    print("=== TESTE SISTEMA IA ===")
    
    sistema = SistemaAcademicoIA()
    
    # Teste análise de turma
    print("\n1. Testando análise de turma...")
    resultado = sistema.analisar_desempenho_turma(1)
    dados = json.loads(resultado)
    print(f"✅ Análise da turma 1: {dados['metricas_gerais']['media_geral']}")
    
    # Teste recomendações aluno
    print("\n2. Testando recomendações para aluno...")
    resultado = sistema.gerar_recomendacoes_aluno(1)
    dados = json.loads(resultado)
    print(f"✅ Recomendações para aluno 1: {len(dados['recomendacoes_personalizadas'])} sugestões")
    
    # Teste relatório gráfico
    print("\n3. Testando geração de relatório...")
    resultado = sistema.gerar_relatorio_grafico(1)
    dados = json.loads(resultado)
    print(f"✅ Relatório gerado: {dados['graficos_gerados'][0]}")
    
    print("\n🎉 Todos os testes passaram!")
    # Retorna após testes IA
    return True

def test_comunicacao_c_python():
    """Testa a comunicação entre C e Python"""
    print("\n=== TESTE COMUNICAÇÃO C-PYTHON ===")

    # Simula chamada do C para Python usando o mesmo interpretador
    comando = [sys.executable, "-c", "from integracao import analisar_desempenho_turma; print(analisar_desempenho_turma(1))"]

    try:
        resultado = subprocess.check_output(comando, text=True)
        dados = json.loads(resultado)
        print(f"✅ Comunicação C-Python funcionando! Turma ID: {dados['turma_id']}")
        return True
    except Exception as e:
        print(f"❌ Erro na comunicação: {e}")
        return False

if __name__ == "__main__":
    test_sistema_ia()
    test_comunicacao_c_python()