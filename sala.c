#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "sala.h"

struct sala {
    char* nomeSala;     // String que representa o nome da sala
    int nEventos;       // Valor de Eventos na lista de eventos desta Sala
    Link listaEventos;  // Ponteiro para inicio da lista eventos
    Link ultimoEvento;  // Ponteiro para o último elemento da lista eventos
};

// Função auxiliar que aloca memória para uma string, eleminando os espaços em branco no inicio e fim
char* myStrCopySala(char* str) {
    int countLeft = 0;
    int countRight = 0;
    int i;
    int tam = strlen(str);

    for (i = 0; i < tam; i++)
        if (str[i] == ' ')
            countLeft++;
        else
            break;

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

// Função que aloca memória para uma sala e atribui os seus parametros
Sala criarSala(char* nomeSala) {
    Sala novaSala = malloc(sizeof(struct sala));
    novaSala->nomeSala = myStrCopySala(nomeSala);
    novaSala->nEventos = 0;
    novaSala->listaEventos = NULL;
    novaSala->ultimoEvento = NULL;
    return novaSala;
}

// Função que liberta a memória alocada para uma sala
void apagarSala(Sala s) {
    Link atual = s->listaEventos;
    while (atual != NULL) {
        Link proximo = getNext(atual);
        apagarEvento(getItem(atual));
        freeNode(atual);
        atual = proximo;
    }
    free(s->nomeSala);
    free(s);
}

// Função que retorna a string que representa o nome da sala
char* getSalaNome(Sala s) {
    return s->nomeSala;
}

// Função que retorna o valor de eventos associados a uma sala
int getSalaNEventos(Sala s) {
    return s->nEventos;
}

// Função que retorna o ponteiro para o inicio da lista de eventos de uma sala
Link getSalaListaEventos(Sala s) {
    return s->listaEventos;
}

// Função que insere um evento na lista de eventos de uma sala, sem verificar conflitos entre datas (retorna: 1 - Sucesso)
int inserirEventoSalaSemVerificar(Sala s, Evento e) {
    Link novo = newNode(NULL, e);

    if (s->listaEventos == NULL) {
        s->listaEventos = novo;
        s->ultimoEvento = novo;
        s->nEventos++;
    }
    else { // O(1)
        insertNext(s->ultimoEvento, novo);
        s->ultimoEvento = novo;
        s->nEventos++;
    }

    return 1;
}

// Função que insere um evento na lista de eventos de uma sala, verificando conflitos entre datas (retorna: 1 - Sucesso | 0 - insucesso)
int inserirEventoSalaOrdenado(Sala s, Evento e) {

    Link atual = s->listaEventos;
    while (atual != NULL) {
        if (conflitoEventos(getItem(atual), e)) {
            return 0;
        }
        atual = getNext(atual);
    }

    Link novoLink = newNode(NULL, e);

    if (s->listaEventos == NULL) {
        s->listaEventos = novoLink;
        s->ultimoEvento = novoLink;
        s->nEventos++;
        return 1;
    }

    if (compararEventoDataAntecede(e, getItem(s->listaEventos))) {
        s->listaEventos = insertBegin(s->listaEventos, e);
        s->nEventos++;
        return 1;
    }

    Link anterior = s->listaEventos;
    atual = getNext(s->listaEventos);

    while (atual != NULL && compararEventoDataAntecede(getItem(atual), e)) {
        anterior = atual;
        atual = getNext(atual);
    }

    insertNext(anterior, novoLink);

    if (atual == NULL) {
        s->ultimoEvento = novoLink;
    }

    s->nEventos++;

    return 1;
}

// Função que retira um evento na lista de eventos de uma sala
void removerEventoSala(Sala s, Evento alvo) {
    Link atual = s->listaEventos;
    Link anterior = NULL;

    while (atual != NULL) {
        if (getItem(atual) == alvo) {
            // Encontrou o evento a remover

            if (anterior == NULL) {
                // É o primeiro da lista
                s->listaEventos = getNext(atual);
            }
            else {
                // Está no meio ou fim
                setNext(anterior, getNext(atual));
            }

            // Verifica se era o último
            if (atual == s->ultimoEvento) {
                s->ultimoEvento = anterior;
            }

            apagarEvento(getItem(atual));
            freeNode(atual);
            s->nEventos--;
            return;
        }

        anterior = atual;
        atual = getNext(atual);
    }
}

// Função que imprime os atributos de uma sala para a consola
void imprimirSala(Sala s) {
    if (getSalaNEventos(s) == 0) {
        printf("Sem eventos.\n");
        return;
    }
    printf("Sala: %s\n", getSalaNome(s));
    Link atual = getSalaListaEventos(s);
    
    while (atual != NULL) {
        Evento e = getItem(atual);
        imprimirEvento(e);
        atual = getNext(atual);
    }
}