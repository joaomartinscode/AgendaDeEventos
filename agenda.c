#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "agenda.h"

static Sala* arraySalas = NULL; // array de salas
static int maxSalas = 0;        // valor total permitido de salas diferentes
static int totalSalas = 0;      // valor atual de salas utilizado no array
static int totalEventos = 0;    // valor atual de eventos em todas as salas

// Função que aloca memória para uma agenda e atribui os seus parametros
void criarAgenda(int max) {
    maxSalas = max;
    totalSalas = 0;
    arraySalas = malloc(sizeof(Sala) * maxSalas);
}

// Função que liberta a memória alocada para uma agenda
void apagarAgenda() {
    int i;
    for (i = 0; i < totalSalas; i++) {
        apagarSala(arraySalas[i]);
    }
    free(arraySalas);
}

// Função que retorna o valor maximo permitido de salas
int getMaxSalas() {
    return maxSalas;
}

// Função que retorna o valor atual de salas
int getTotalSalas() {
    return totalSalas;
}

// Função que retorna o valor atual de eventos em todas as salas
int getTotalEventos() {
    return totalEventos;
}

// Função que retorna o array de salas
Sala* getListaSalas() {
    return arraySalas;
}

// Função que retorna uma sala atravéz de um nome
Sala getSalaPorNome(char* nomeSala) {
    int i;
    for (i = 0; i < totalSalas; i++) {
        if (strcmp(getSalaNome(arraySalas[i]), nomeSala) == 0) {
            return arraySalas[i];
        }
    }
    return NULL;
}

// Função ordena um array de eventos
void ordenarArrayEventos(Evento* arrayEventos, int n) {
    if (n <= 1) return;
    optimizedinsertionsort(arrayEventos, 0, n - 1);
}

// Função que retorna um array de eventos com todos os eventos da agenda, ordenados
Evento* getTodosEventosOrdenados() {
    int idx = 0;
    int i;

    if (totalSalas == 0 || totalEventos == 0) {
        return NULL;
    }

    Evento* eventos = malloc(sizeof(Evento) * totalEventos);

    for (i = 0; i < totalSalas; i++) {
        Sala sala = arraySalas[i];
        Link atual = getSalaListaEventos(sala);

        while (atual != NULL) {
            eventos[idx++] = getItem(atual);
            atual = getNext(atual);
        }
    }

    ordenarArrayEventos(eventos, totalEventos);
    return eventos;
}

// Função que retorna um array de eventos, de uma sala, cuja data fornecida se encontra dentro da duração desses eventos
Evento* getEventoSalaPorNomeEData(char* nomeSala, Data dataConsulta, int* totalEncontrados) {
    *totalEncontrados = 0;

    if (totalSalas == 0 || totalEventos == 0) return NULL;

    Sala sala = getSalaPorNome(nomeSala);
    if (sala == NULL) return NULL;

    int nEventos = getSalaNEventos(sala);
    if (nEventos == 0) return NULL;

    Link atual = getSalaListaEventos(sala);

    Evento* eventos = malloc(sizeof(Evento) * nEventos);

    int idx = 0;
    while (atual != NULL) {
        Evento e = getItem(atual);
        if (compararDataDentroDataDia(getEventoDataInicio(e), getEventoDataFim(e), dataConsulta)) {
            eventos[idx++] = e;
        }
        atual = getNext(atual);
    }

    ordenarArrayEventos(eventos, idx);
    *totalEncontrados = idx;
    return eventos;
}

// Função que retorna um array de eventos, um de cada sala, cuja data fornecida se encontra, ordenados
Evento* getEventosPorData(Data dataConsulta, int* totalEncontrados) {
    int i;
    if (totalSalas == 0 || totalEventos == 0) {
        *totalEncontrados = 0;
        return NULL;
    }

    Evento* eventos = malloc(sizeof(Evento) * totalEventos);

    int idx = 0;
    for (i = 0; i < totalSalas; i++) {
        Sala sala = arraySalas[i];
        Link atual = getSalaListaEventos(sala);

        while (atual != NULL) {
            Evento e = getItem(atual);
            if (compararDataDentroDataDia(getEventoDataInicio(e), getEventoDataFim(e), dataConsulta)) {
                eventos[idx++] = e;
            }
            atual = getNext(atual);
        }
    }

    if (idx == 0) {
        free(eventos);
        *totalEncontrados = 0;
        return NULL;
    }

    ordenarArrayEventos(eventos, idx);

    *totalEncontrados = idx;
    return eventos;
}

// Função que retorna um array dos N primeiros eventos de entre todos os N primeiros eventos de cada sala, ordenados
Evento* getNEventosOrdenados(int n, int* totalEncontrados) {
    int i;
    if (totalEventos == 0 || n <= 0) {
        *totalEncontrados = 0;
        return NULL;
    }

    Evento* eventosTemp = malloc(sizeof(Evento) * (n * totalSalas));

    int idx = 0;
    for (i = 0; i < totalSalas; i++) {
        Sala sala = arraySalas[i];
        Link atual = getSalaListaEventos(sala);

        int count = 0;
        while (atual != NULL && count < n) {
            eventosTemp[idx++] = getItem(atual);
            atual = getNext(atual);
            count++;
        }
    }

    ordenarArrayEventos(eventosTemp, idx);

    int limite = idx < n ? idx : n;
    Evento* eventosFinal = malloc(sizeof(Evento) * limite);
    for (i = 0; i < limite; i++) {
        eventosFinal[i] = eventosTemp[i];
    }

    free(eventosTemp);
    *totalEncontrados = limite;
    return eventosFinal;
}

// Função que retorna um array dos N primeiros eventos de entre todos os N primeiros eventos de cada sala a partir de uma data, ordenados
Evento* getNEventosDataOrdenados(int n, Data dataLimite, int* totalEncontrados) {
    int i;
    if (totalEventos == 0 || n <= 0) {
        *totalEncontrados = 0;
        return NULL;
    }

    Evento* eventosTemp = malloc(sizeof(Evento) * (n * totalSalas));

    int idx = 0;
    for (i = 0; i < totalSalas; i++) {
        Sala sala = arraySalas[i];
        Link atual = getSalaListaEventos(sala);

        int count = 0;
        while (atual != NULL && count < n) {
            Evento e = getItem(atual);
            if (compararDataAntecede(dataLimite, getEventoDataInicio(e))) {
                eventosTemp[idx++] = e;
                count++;
            }
            atual = getNext(atual);
        }
    }

    ordenarArrayEventos(eventosTemp, idx);

    int limite = idx < n ? idx : n;
    Evento* eventosFinal = malloc(sizeof(Evento) * limite);
    if (eventosFinal == NULL) {
        free(eventosTemp);
        *totalEncontrados = 0;
        return NULL;
    }
    for (i = 0; i < limite; i++) {
        eventosFinal[i] = eventosTemp[i];
    }

    free(eventosTemp);

    *totalEncontrados = limite;
    return eventosFinal;
}

// Função que retorna um array de todos os eventos entre duas datas
Evento* getEventosEntreDatas(Data dataInicio, Data dataFim, int* totalEncontrados) {
    int i;
    *totalEncontrados = 0;

    if (totalEventos == 0) {
        return NULL;
    }

    Evento* todosEventos = getTodosEventosOrdenados();

    Evento* eventosFiltrados = malloc(sizeof(Evento) * totalEventos);

    int idx = 0;
    for (i = 0; i < totalEventos; i++) {
        Evento e = todosEventos[i];
        Data inicioEvento = getEventoDataInicio(e);
        Data fimEvento = getEventoDataFim(e);

        if (!compararDataAntecedeDia(fimEvento, dataInicio) && !compararDataAntecedeDia(dataFim, inicioEvento)) {
            eventosFiltrados[idx++] = e;
        }
    }

    free(todosEventos);

    if (idx == 0) {
        free(eventosFiltrados);
        *totalEncontrados = 0;
        return NULL;
    }

    *totalEncontrados = idx;
    return eventosFiltrados;
}

// Função que adiciona um evento ao fim da lista de eventos da sala respectiva, sem verificação de conflitos
ResultadoInsercao adicionarEventoAgendaSemVerificar(Evento e) {
    int i;
    char* nomeSalaEvento = getEventoNomeSala(e);

    // Verificar se sala já existe, se sim, inserir evento
    for (i = 0; i < totalSalas; i++) {
        if (strcmp(getSalaNome(arraySalas[i]), nomeSalaEvento) == 0) {
            inserirEventoSalaSemVerificar(arraySalas[i], e);
            totalEventos++;
            return INSERCAO_OK;
        }
    }

    // Verificar se podemos inserir nova sala
    if (totalSalas >= maxSalas) {
        return INSERCAO_LIMITE_SALAS;
    }

    // Criar nova sala e inserir evento
    Sala nova = criarSala(nomeSalaEvento);
    inserirEventoSalaSemVerificar(nova, e);
    arraySalas[totalSalas++] = nova;
    totalEventos++;
    return INSERCAO_OK;
}

// Função que adiciona um evento ao fim da lista de eventos da sala respectiva, verificando se há conflitos
ResultadoInsercao adicionarEventoAgendaOrdenado(Evento e) {
    int i;
    char* nomeSalaEvento = getEventoNomeSala(e);

    // verificar se sala já existe, se sim, verificar se podemos inserir evento
    for (i = 0; i < totalSalas; i++) {
        if (strcmp(getSalaNome(arraySalas[i]), nomeSalaEvento) == 0) {
            int sucesso = inserirEventoSalaOrdenado(arraySalas[i], e);
            if (sucesso) totalEventos++;
            return sucesso ? INSERCAO_OK : INSERCAO_CONFLITO;
        }
    }

    // verificar se podemos inserir nova sala
    if (totalSalas >= maxSalas) {
        return INSERCAO_LIMITE_SALAS;
    }

    // criar nova sala e inserir evento
    Sala nova = criarSala(nomeSalaEvento);
    inserirEventoSalaSemVerificar(nova, e);
    arraySalas[totalSalas++] = nova;
    totalEventos++;
    return INSERCAO_OK;
}

// Função que remove o evento correspondente a data e sala fornecido
int removerEventoPorDataSala(Data dataConsulta, char* nomeSala) {
    Sala sala = getSalaPorNome(nomeSala);
    if (sala == NULL) return 0;

    Evento eventoAlvo = NULL;

    Link atual = getSalaListaEventos(sala);
    while (atual != NULL) {
        Evento evento = getItem(atual);
        Data dataInicio = getEventoDataInicio(evento);
        Data dataFim = getEventoDataFim(evento);
        if (compararDataDentroData(dataInicio, dataFim, dataConsulta)) {
            eventoAlvo = evento;
            break;
        }
        atual = getNext(atual);
    }

    if (eventoAlvo != NULL) {
        removerEventoSala(sala, eventoAlvo);
        totalEventos--;
        return 1;
    }

    return 0;
}

// Função que remove todos os eventos que antecedem ou contêm a data fornecida
int removerEventosPorData(Data dataConsulta) {
    int removidos = 0, eliminar = 0, i;

    for (i = 0; i < totalSalas; i++) {
        Sala sala = arraySalas[i];
        Link atual = getSalaListaEventos(sala);

        while (atual != NULL) {
            Evento evento = getItem(atual);
            Link proximo = getNext(atual);

            Data inicio = getEventoDataInicio(evento);
            Data fim = getEventoDataFim(evento);

            eliminar = 0;

            // Eliminar se dataInicio < dataConsulta
            if (compararDataAntecedeDia(inicio, dataConsulta)) {
                eliminar = 1;
            }
            // Eliminiar se dataConsulta estiver dentro do intervalo [inicio, fim]
            else if (!compararDataAntecedeDia(dataConsulta, inicio) &&
                !compararDataAntecedeDia(fim, dataConsulta)) {
                eliminar = 1;
            }

            if (eliminar) {
                removerEventoSala(sala, evento);
                totalEventos--;
                removidos++;
            }

            atual = proximo;
        }
    }

    return removidos;
}

// Função principal que inicializa a agenda através do ficheiro agenda.txt
ResultadoInsercao* processarAgenda(FILE* fAgenda, int* nResultados) {
    int i;
    int nEventos = 0, nSalas = 0;
    leCabecalhoAgenda(fAgenda, &nEventos, &nSalas);
    criarAgenda(nSalas);

    ResultadoInsercao* resultados = malloc(sizeof(ResultadoInsercao) * nEventos);
    if (!resultados) return NULL;

    for (i = 0; i < nEventos; i++) {
        Evento e = leLinhaEventos(fAgenda);
        adicionarEventoAgendaSemVerificar(e);
        resultados[i] = INSERCAO_OK;
    }

    *nResultados = nEventos;
    return resultados;
}

// Função que tenta inserir os eventos de eventos.txt na agenda
ResultadoInsercao* processarEventos(FILE* fEventos, int* nResultados) {
    int i;
    int nEventos = 0;
    leCabecalhoEventos(fEventos, &nEventos);

    ResultadoInsercao* resultados = malloc(sizeof(ResultadoInsercao) * nEventos);
    if (!resultados) return NULL;

    for (i = 0; i < nEventos; i++) {
        Evento e = leLinhaEventos(fEventos);
        ResultadoInsercao r = adicionarEventoAgendaOrdenado(e);
        resultados[i] = r;

        if (r != INSERCAO_OK) {
            apagarEvento(e);
        }
    }

    *nResultados = nEventos;
    return resultados;
}

