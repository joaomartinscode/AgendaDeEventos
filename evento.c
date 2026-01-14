#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "evento.h"

struct evento {
    Data dataInicio;            // Ponteiro para a Data de início do evento
    Data dataFim;               // Ponteiro para a Data de fim do evento
    int duracao;                // Duração do evento em minutos
    char* nomeSala;             // String que representa a sala onde o evento decorre
    char* nomeEvento;           // String que representa o nome do evento
    char* pessoaResponsavel;    // String que representa o nome da pessoa responsável pelo evento
};

// Função auxiliar que aloca memória para uma string, eleminando os espaços em branco no inicio e fim
char* myStrCopyEvento(char* str) {
    int countLeft = 0;
    int countRight = 0;
    int i;
    int tam = strlen(str);

    // conta os brancos a esquerda
    for (i = 0; i < tam; i++)
        if (str[i] == ' ')
            countLeft++;
        else
            break;

    // conta os brancos a direita
    for (i = tam - 1; i >= 0; i--)
        if (str[i] == ' ')
            countRight++;
        else
            break;

    tam = tam - countLeft - countRight;
    tam = tam < 0 ? 0 : tam;

    char* s2 = malloc(sizeof(char) * (tam + 1));

    if (tam > 0)
        strncpy(s2, str + countLeft, tam);
    s2[tam] = '\0';

    return s2;
}

// Função que aloca memória para um evento e atribui os seus parametros
Evento criarEvento(int ano, int mes, int dia, int hora, int minuto, int duracao,
    char* nomeSala, char* nomeEvento, char* pessoaResponsavel) {
    Evento novoEvento = malloc(sizeof(struct evento));
    Data dataInicio = criarData(ano, mes, dia, hora, minuto);
    novoEvento->dataInicio = dataInicio;
    novoEvento->duracao = duracao;
    novoEvento->dataFim = criarDataFim(dataInicio, duracao);
    novoEvento->nomeSala = myStrCopyEvento(nomeSala);
    novoEvento->nomeEvento = myStrCopyEvento(nomeEvento);
    novoEvento->pessoaResponsavel = myStrCopyEvento(pessoaResponsavel);
    return novoEvento;
}

// Função que liberta a memória alocada para um evento
void apagarEvento(Evento e) {
    apagarData(e->dataInicio);
    apagarData(e->dataFim);
    free(e->nomeSala);
    free(e->nomeEvento);
    free(e->pessoaResponsavel);
    free(e);
}

// Função que retorna a data de inicio de um evento
Data getEventoDataInicio(Evento e) {
    return e->dataInicio;
}

// Função que retorna a data do fim de um evento
Data getEventoDataFim(Evento e) {
    return e->dataFim;
}

// Função que retorna o valor da duração do eventos (em minutos)
int getEventoDuracao(Evento e) {
    return e->duracao;
}

// Função que retorna a string que representa o nome da sala onde o evento decorre
char* getEventoNomeSala(Evento e) {
    return e->nomeSala;
}

// Função que retorna a string que representa o nome do evento
char* getEventoNome(Evento e) {
    return e->nomeEvento;
}

// Função que retorna a string que representa a pessoa responsável pelo evento
char* getEventoPessoaResponsavel(Evento e) {
    return e->pessoaResponsavel;
}

// Função que recebe dois eventos e retorna se as datas de inicio são iguais
int compararEventoDataIgual(Evento e1, Evento e2) {
    return compararDataIgual(e1->dataInicio, e2->dataInicio);
}

// Função que recebe dois eventos e retorna se as datas de inicio são iguais (sem considerar horas e minutos)
int compararEventoDataIgualDia(Evento e1, Evento e2) {
    return compararDataIgualDia(e1->dataInicio, e2->dataInicio);
}

// Função que recebe dois eventos e retorna se a data de inicio de um antecedo o outro, e no caso de igualdade compara as salas
int compararEventoDataAntecede(Evento e1, Evento e2) {
    if (compararDataAntecede(e1->dataInicio, e2->dataInicio))
        return 1;

    if (compararDataIgual(e1->dataInicio, e2->dataInicio))
        return strcmp(e1->nomeSala, e2->nomeSala) < 0;

    return 0;
}

// Função que recebe dois eventos e retorna se a data de inicio de um antecedo o outro, e no caso de igualdade compara as salas (sem considerar horas e minutos)
int compararEventoDataAntecedeDia(Evento e1, Evento e2) {
    if (compararDataAntecedeDia(e1->dataInicio, e2->dataInicio))
        return 1;

    if (compararDataIgualDia(e1->dataInicio, e2->dataInicio))
        return strcmp(e1->nomeSala, e2->nomeSala) < 0;

    return 0;
}

// Função que recebe dois eventos e retorna se há conflito entre os dois a nível de datas
int conflitoEventos(Evento e1, Evento e2) {
    Data dataInicioA = getEventoDataInicio(e1);
    Data dataFimA = getEventoDataFim(e1);
    Data dataInicioB = getEventoDataInicio(e2);
    Data dataFimB = getEventoDataFim(e2);

    // Verifica se há sobreposição: "A" começa antes de "B" terminar e "B" começa antes de "A" terminar
    if (compararDataAntecede(dataInicioA, dataFimB) && compararDataAntecede(dataInicioB, dataFimA)) {
        return 1; // Conflito
    }

    return 0; // Sem conflito
}

// Função que imprime os atributos de um evento para a consola
void imprimirEvento(Evento e) {
    Data dInicio = e->dataInicio;
    printf("Evento: %s\n", e->nomeEvento);
    printf("Sala: %s\n", e->nomeSala);
    printf("Responsavel: %s\n", e->pessoaResponsavel);
    printf("Inicio: ");
    printData(dInicio);
    printf("Duracao: %d minutos\n\n", e->duracao);
}


