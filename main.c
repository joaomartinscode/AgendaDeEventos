#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "agenda.h"
#include "dados.h"
#include "sort.h"

#define MAX_INPUT 256 // limite de caracteres permitidos em linha de instruções

// ------------- FUNÇÕES AUXILIARES 

// Função que recebe um array de resultados e imprime-os para a consola
void imprimirResultados(ResultadoInsercao* resultados, int nResultados) {
    int i;
    for (i = 0; i < nResultados; i++) {
        ResultadoInsercao r = resultados[i];
        if (r == INSERCAO_OK) {
            printf("Inserido com sucesso!\n");
        }
        else if (r == INSERCAO_CONFLITO) {
            printf("Conflito de datas\n");
        }
        else if (r == INSERCAO_LIMITE_SALAS) {
            printf("Limite de salas atingido\n");
        }
    }
}

// Função que recebe um array de eventos e imprime-os para a consola
void imprimirEventos(Evento* eventos, int total) {
    int i;
    for (i = 0; i < total; i++) {
        imprimirEvento(eventos[i]);
    }
}

// ------------- FUNÇÕES COMANDO 

// (r) Registar evento
void ComandoR(char* input) {
    int ano, mes, dia, hora, minuto, duracao;
    char buffer[MAX_INPUT];

    if (sscanf(input + 2, "%d %d %d %d %d %d %[^\n]", &ano, &mes, &dia, &hora, &minuto, &duracao, buffer) != 7) {
        printf("Formato inválido. Esperado: r <ano> <mes> <dia> <hora> <minuto> <duracao> <nome da sala>:<nome do evento>:<nome de responsavel>\n");
        return;
    }

    char* nomeSala = strtok(buffer, ":");
    char* nomeEvento = strtok(NULL, ":");
    char* pessoaResponsavel = strtok(NULL, ":");

    if (!nomeSala || !nomeEvento || !pessoaResponsavel) {
        printf("Formato invalido nos campos de texto. Esperado: <nome da sala>:<nome do evento>:<nome de responsavel>\n");
        return;
    }

    Evento e = criarEvento(ano, mes, dia, hora, minuto, duracao, nomeSala, nomeEvento, pessoaResponsavel);
    ResultadoInsercao r = adicionarEventoAgendaOrdenado(e);

    imprimirResultados(&r, 1);
}

// (d) Apagar evento
void ComandoD(char* input) {
    int ano, mes, dia, hora, minuto;
    char nomeSala[MAX_INPUT] = "\0";

    if (sscanf(input + 2, "%d %d %d %d %d %[^\n]", &ano, &mes, &dia, &hora, &minuto, nomeSala) != 6) {
        printf("Formato invalido. Esperado: d <ano> <mes> <dia> <hora> <minuto> <nome da sala>\n");
        return;
    }

    if (strlen(nomeSala) == 0) {
        printf("Formato invalido nos campos de texto. Esperado: <nome da sala>\n");
        return;
    }

    Data dataConsulta = criarData(ano, mes, dia, hora, minuto);

    int resultado = removerEventoPorDataSala(dataConsulta, nomeSala);

    if (!resultado) {
        printf("Sem eventos.\n");
    }

    apagarData(dataConsulta);
}

// (do) Apagar os eventos anteriores ou iguais a uma determinada data 
void ComandoDO(char* input) {
    int ano, mes, dia;

    if (sscanf(input + 3, "%d %d %d", &ano, &mes, &dia) != 3) {
        printf("Formato invalido. Esperado: do <ano> <mes> <dia>\n");
        return;
    }

    Data dataConsulta = criarData(ano, mes, dia, 0, 0);

    int resultado = removerEventosPorData(dataConsulta);

    if (!resultado) {
        printf("Sem eventos.\n");
    }

    apagarData(dataConsulta);
}

// (lr) Listar os eventos de uma sala
void ComandoLR(char* input) {
    char* nomeSala = input + 3;

    if (strlen(nomeSala) == 0) {
        printf("Formato invalido. Esperado: lr <nome_sala>\n");
        return;
    }

    imprimirSala(getSalaPorNome(nomeSala));
}

// (lrd) Listar os eventos de uma sala para uma determinada data
void ComandoLRD(char* input) {
    char nomeSala[100];
    int ano, mes, dia;

    if (sscanf(input + 4, "%s %d %d %d", nomeSala, &ano, &mes, &dia) != 4) {
        printf("Formato invalido. Esperado: lrd <nomeSala> <ano> <mes> <dia>\n");
        return;
    }

    Data dataConsulta = criarData(ano, mes, dia, 0, 0);

    int total = 0;
    Evento* eventos = getEventoSalaPorNomeEData(nomeSala, dataConsulta, &total);

    if (eventos == NULL || total == 0) {
        printf("Sem eventos.\n");
    }
    else {
        imprimirEventos(eventos, total);
        free(eventos);
    }

    apagarData(dataConsulta);
}

// (ln) Listar os primeiros n eventos
void ComandoLN(char* input) {
    int n;
    if (sscanf(input + 3, "%d", &n) != 1 || n <= 0) {
        printf("Formato invalido. Esperado: ln <n>\n");
        return;
    }

    int total;
    Evento* eventos = getNEventosOrdenados(n, &total);

    if (eventos == NULL || total == 0) {
        printf("Sem eventos.\n");
    }
    else {
        imprimirEventos(eventos, total);
        free(eventos);
    }
}

// (lnd) Listar os primeiros n eventos a partir de uma determinada data
void ComandoLND(char* input) {
    int n, ano, mes, dia;

    if (sscanf(input + 4, "%d %d %d %d", &n, &ano, &mes, &dia) != 4) {
        printf("Formato invalido. Esperado: lnd <n> <ano> <mes> <dia>\n");
        return;
    }

    Data dataConsulta = criarData(ano, mes, dia, 0, 0);

    int total = 0;
    Evento* eventos = getNEventosDataOrdenados(n, dataConsulta, &total);

    if (eventos == NULL || total == 0) {
        printf("Sem eventos.\n");
    }
    else {
        imprimirEventos(eventos, total);
        free(eventos);
    }

    apagarData(dataConsulta);
}

// (lad) Listar todos eventos de uma determinada data
void ComandoLAD(char* input) {
    int ano, mes, dia;

    if (sscanf(input + 4, "%d %d %d", &ano, &mes, &dia) != 3) {
        printf("Formato invalido. Esperado: lad <ano> <mes> <dia>\n");
        return;
    }

    Data dataConsulta = criarData(ano, mes, dia, 0, 0);

    int total = 0;
    Evento* eventos = getEventosPorData(dataConsulta, &total);

    if (eventos == NULL || total == 0) {
        printf("Sem eventos.\n");
    }
    else {
        imprimirEventos(eventos, total);
        free(eventos);
    }

    apagarData(dataConsulta);
}

// (lbd) Listar os eventos entre 2 datas
void ComandoLBD(char* input) {
    int anoInicio, mesInicio, diaInicio;
    int anoFim, mesFim, diaFim;

    if (sscanf(input + 4, "%d %d %d %d %d %d",
        &anoInicio, &mesInicio, &diaInicio, &anoFim, &mesFim, &diaFim) != 6) {
        printf("Formato invalido. Esperado: lbd <anoInicio> <mesInicio> <diaInicio> <anoFim> <mesFim> <diaFim>\n");
        return;
    }

    Data dataInicio = criarData(anoInicio, mesInicio, diaInicio, 0, 0);
    Data dataFim = criarData(anoFim, mesFim, diaFim, 23, 59);

    int total = 0;
    Evento* eventos = getEventosEntreDatas(dataInicio, dataFim, &total);

    if (eventos == NULL || total == 0) {
        printf("Sem eventos.\n");
    }
    else {
        imprimirEventos(eventos, total);
        free(eventos);
    }

    apagarData(dataInicio);
    apagarData(dataFim);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Formato invalido. Esperado: <executavel.exe> <ficheiro_agenda.txt> <ficheiro_eventos.txt>\n");
        return 0;
    }
    
    printf("\nA inserir eventos de %s\n", argv[1]);
    FILE* fAgenda = fopen(argv[1], "r");
    if (fAgenda == NULL) {
        printf("Erro ao abrir \"%s\"\n", argv[1]);
        return 1;
    } else {
        int nResultadosAgenda;
        ResultadoInsercao* resultadosAgenda = processarAgenda(fAgenda, &nResultadosAgenda);
        imprimirResultados(resultadosAgenda, nResultadosAgenda);
        free(resultadosAgenda);
        fclose(fAgenda);
    }

    printf("\nA inserir eventos de %s\n", argv[2]);
    FILE* fEventos = fopen(argv[2], "r");
    if (fEventos == NULL) {
        printf("Erro ao abrir \"%s\"\n", argv[2]);
        return 2;
    } else {
        int nResultadosEventos;
        ResultadoInsercao* resultadosEventos = processarEventos(fEventos, &nResultadosEventos);
        imprimirResultados(resultadosEventos, nResultadosEventos);
        free(resultadosEventos);
        fclose(fEventos);
    }

    char input[MAX_INPUT];

    while (1) {
        printf(":> ");

        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) { break; }

        if (strncmp(input, "r ", 2) == 0) {
            ComandoR(input);
        }
        else if (strncmp(input, "d ", 2) == 0) {
            ComandoD(input);
        }
        else if (strncmp(input, "do ", 3) == 0) {
            ComandoDO(input);
        }
        else if (strncmp(input, "lr ", 3) == 0) {
            ComandoLR(input);
        }
        else if (strncmp(input, "lrd ", 4) == 0) {
            ComandoLRD(input);
        }
        else if (strncmp(input, "ln ", 3) == 0) {
            ComandoLN(input);
        }
        else if (strncmp(input, "lnd ", 4) == 0) {
            ComandoLND(input);
        }
        else if (strncmp(input, "lad ", 4) == 0) {
            ComandoLAD(input);
        }
        else if (strncmp(input, "lbd ", 4) == 0) {
            ComandoLBD(input);
        }
        else {
            printf("Comando nao reconhecido.\n");
        }
    }

    FILE* fNovaAgenda = fopen(argv[1], "w");
    if (!fNovaAgenda) {
        printf("Erro ao reabrir \"%s\" para escrita\n", argv[1]);
        return 3;
    }
    escreverAgenda(fNovaAgenda);
    fclose(fNovaAgenda);

    return 0;
}
