#ifndef __EVENTO_H__
#define __EVENTO_H__

#include "data.h"

typedef struct evento* Evento;

Evento criarEvento(int, int, int, int, int, int, char*, char*, char*);
void apagarEvento(Evento);

Data getEventoDataInicio(Evento);
Data getEventoDataFim(Evento);
int getEventoDuracao(Evento);
char* getEventoNomeSala(Evento);
char* getEventoNome(Evento);
char* getEventoPessoaResponsavel(Evento);

int compararEventoDataIgual(Evento, Evento);
int compararEventoDataIgualDia(Evento, Evento);
int compararEventoDataAntecede(Evento, Evento);
int compararEventoDataAntecedeDia(Evento, Evento);

int conflitoEventos(Evento, Evento);

void imprimirEvento(Evento);

#endif
