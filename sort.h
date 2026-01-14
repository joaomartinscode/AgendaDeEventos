#ifndef __SORT_H__
#define __SORT_H__

#include "evento.h"

typedef Evento Item;

#define less(A, B) (compararEventoDataAntecede(A, B))
#define exch(A, B) { Item t = A; A = B; B = t; } 
#define compexch(A, B) if (less(B, A)) exch(A, B)

void selectionsort(Item a[], int l, int r);
void insertionsort(Item a[], int l, int r);
void optimizedinsertionsort(Item a[], int l, int r);
void bubblesort(Item a[], int l, int r);
void shellsort(Item a[], int l, int r);
void quicksort(Item a[], int l, int r);
void optimizedquicksort(Item a[], int l, int r);
void heapsort(Item a[], int l, int r);


#endif
