#include <stdio.h>
#include <stdlib.h>

#include "listaEvento.h"

struct node {
	Item item;
	Link next;
};

// Função que aloca memória para um nó da lista
Link newNode(Link l, Item item) {
	Link newNode = (Link)malloc(sizeof(struct node));
	newNode->item = item;
	newNode->next = l;
	return newNode;
}

// Função que liberta a memória alocada para um nó da lista
void freeNode(Link l) {
	free(l);
}

// Função que retorna o ponteiro para o próximo nó da lista
Link getNext(Link l) {
	return l->next;
}

// Função que retorna o ponteiro para o item de um nó
Item getItem(Link l) {
	return l->item;
}

// Função que insere um nó X após um nó T
void insertNext(Link x, Link t) {
	t->next = x->next;
	x->next = t;
}

// Função que modifica o próximo nó de X como T
void setNext(Link x, Link t) {
	if (x != NULL)
		x->next = t;
}

// Função que remove da lista (sem libertar memória) o próximo nó de X
Link deleteNext(Link x) {
	Link t = x->next;
	x->next = t->next;
	t->next = NULL;
	return t;
}

// Função que insere no inicio da lista um nó X (retornando o novo cabeçalho da lista)
Link insertBegin(Link x, Item i) {
	return newNode(x, i);
}

// Função que insere no final da lista um nó X (retornando o novo cabeçalho da lista se necessário)
Link insertEnd(Link x, Item i) {
	Link t = newNode(NULL, i);
	Link aux;

	// Se lista está vazia, t será o cabeçalho da lista
	if (x == NULL) return t;

	for (aux = x; aux->next != NULL; aux = aux->next);

	insertNext(aux, t);

	return x;
}

// Função que remove da lista (libertando memória) o primeiro nó (retornando o novo cabeçalho da lista)
Link deleteBegin(Link list) {
	Link t = list->next;
	freeNode(list);
	return t;
}
