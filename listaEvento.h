#ifndef __LISTAEVENTO_H__
#define __LISTAEVENTO_H__

#include "evento.h"

typedef Evento Item;
typedef struct node* Link;

Link newNode(Link, Item);
void freeNode(Link);
Link getNext(Link);
Item getItem(Link);

void insertNext(Link, Link);
void setNext(Link, Link);
Link deleteNext(Link);

Link insertBegin(Link, Item);
Link insertEnd(Link, Item);

Link deleteBegin(Link);

#endif
