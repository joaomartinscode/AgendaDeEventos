#ifndef __SALA_H__
#define __SALA_H__

#include "evento.h"
#include "listaEvento.h"

typedef struct sala* Sala;

Sala criarSala(char*);
void apagarSala(Sala);

char* getSalaNome(Sala);
int getSalaNEventos(Sala);
Link getSalaListaEventos(Sala);

int inserirEventoSalaSemVerificar(Sala, Evento);
int inserirEventoSalaOrdenado(Sala, Evento);

void removerEventoSala(Sala, Evento);

void imprimirSala(Sala);

#endif
