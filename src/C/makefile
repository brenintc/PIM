# Compilador
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

# Arquivos objeto
OBJS = main.o autenticacao.o academico.o arquivos.o validacoes.o

# Nome do executável
TARGET = sistema_academico

# Regra principal
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Regras de compilação
main.o: main.c autenticacao.h academico.h arquivos.h validacoes.h
	$(CC) $(CFLAGS) -c main.c

autenticacao.o: autenticacao.c autenticacao.h
	$(CC) $(CFLAGS) -c autenticacao.c

academico.o: academico.c academico.h
	$(CC) $(CFLAGS) -c academico.c

arquivos.o: arquivos.c arquivos.h academico.h
	$(CC) $(CFLAGS) -c arquivos.c

validacoes.o: validacoes.c validacoes.h
	$(CC) $(CFLAGS) -c validacoes.c

# Limpeza
clean:
	rm -f $(OBJS) $(TARGET)

# Instalação (criar diretórios)
init:
	mkdir -p data backups

.PHONY: clean init

integracao_python.o: integracao_python.c integracao_python.h autenticacao.h academico.h
	$(CC) $(CFLAGS) -c integracao_python.c

# Adicionar aos OBJS
OBJS = main.o autenticacao.o academico.o arquivos.o validacoes.o integracao_python.o