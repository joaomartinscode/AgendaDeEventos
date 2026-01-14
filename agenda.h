#ifndef __AGENDA_H__
#define __AGENDA_H__

#include "sala.h"
#include "dados.h"
#include "sort.h"

typedef enum {
    INSERCAO_OK,
    INSERCAO_CONFLITO,
    INSERCAO_LIMITE_SALAS
} ResultadoInsercao;

void criarAgenda(int);
void apagarAgenda();

int getMaxSalas();
int getTotalSalas();
int getTotalEventos();

Sala* getListaSalas();
Sala getSalaPorNome(char*);

Evento* getTodosEventosOrdenados();
Evento* getEventoSalaPorNomeEData(char*, Data, int*);
Evento* getEventosPorData(Data, int*);
Evento* getNEventosOrdenados(int, int*);
Evento* getNEventosDataOrdenados(int, Data, int*);
Evento* getEventosEntreDatas(Data, Data, int*);

ResultadoInsercao adicionarEventoAgendaSemVerificar(Evento);
ResultadoInsercao adicionarEventoAgendaOrdenado(Evento);

int removerEventoPorDataSala(Data, char*);
int removerEventosPorData(Data);

ResultadoInsercao* processarAgenda(FILE*, int*);
ResultadoInsercao* processarEventos(FILE*, int* );

#endif
