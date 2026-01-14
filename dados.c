#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dados.h"

#define BUFFER_SIZE 2048

char buffer[BUFFER_SIZE];

// Função que lê o cabeçalho de um ficheiro "agenda.txt"
void leCabecalhoAgenda(FILE* fAgenda, int* nEventos, int* nSalas) {
    fscanf(fAgenda, "%d%d ", nEventos, nSalas);
}

// Função que lê o cabeçalho de um ficheiro "eventos.txt"
void leCabecalhoEventos(FILE* fEventos, int* nEventos) {
    fscanf(fEventos, "%d ", nEventos);
}

// Função que lê uma linha de texto de um ficheiro e gera e retorna um evento
Evento leLinhaEventos(FILE* ficheiro) {
    char* nomeSala;
    char* nomeEvento;
    char* pessoaResponsavel;
    int ano, mes, dia, hora, min, duracao;

    fscanf(ficheiro, "%i%i%i%i%i%i ", &ano, &mes, &dia, &hora, &min, &duracao);

    fgets(buffer, BUFFER_SIZE, ficheiro);
    buffer[strlen(buffer) - 1] = '\0';

    nomeSala = strtok(buffer, ":");
    nomeEvento = strtok(NULL, ":");
    pessoaResponsavel = strtok(NULL, ":");

    Evento evento = criarEvento(ano, mes, dia, hora, min, duracao, nomeSala, nomeEvento, pessoaResponsavel);
    return evento;
}

// Função que gera um ficheiro "agenda.txt" com dados de agenda.c
void escreverAgenda(FILE* ficheiro) {
    int totalSalas = getTotalSalas();
    int totalEventos = getTotalEventos();
    int i;

    fprintf(ficheiro, "%d %d\n", totalEventos, totalSalas);

    Evento* eventos = getTodosEventosOrdenados();

    for (i = 0; i < totalEventos; i++) {
        Data d = getEventoDataInicio(eventos[i]);
        int duracao = getEventoDuracao(eventos[i]);
        char* nomeSala = getEventoNomeSala(eventos[i]);
        char* nomeEvento = getEventoNome(eventos[i]);
        char* pessoa = getEventoPessoaResponsavel(eventos[i]);

        fprintf(ficheiro, "%04d %02d %02d %02d %02d %d %s : %s : %s\n",
            getDataAno(d), getDataMes(d), getDataDia(d),
            getDataHora(d), getDataMinuto(d), duracao,
            nomeSala, nomeEvento, pessoa);
    }

    free(eventos);
}
