#ifndef __DADOS_H__
#define __DADOS_H__

#include "agenda.h"

void leCabecalhoAgenda(FILE*, int*, int*);
void leCabecalhoEventos(FILE*, int*);
Evento leLinhaEventos(FILE*);
void escreverAgenda(FILE*);

#endif
