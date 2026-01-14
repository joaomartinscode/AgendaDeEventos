#include <stdlib.h>
#include <stdio.h>
#include "data.h"

struct data {
    int ano;
    int mes;
    int dia;
    int hora;
    int minuto;
};

// Função auxiliar que retorna o valor total de dias de um mês
int diasNoMes(int mes, int ano) {
    switch (mes) {
    case 4: case 6: case 9: case 11:
        return 30;
    case 2:
        // Verifica se ano bissexto
        if ((ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0))
            return 29;
        else
            return 28;
    default:
        return 31;
    }
}

// Função que aloca memória para uma data de inicio e atribui os seus parametros
Data criarData(int ano, int mes, int dia, int hora, int minuto) {
    Data novaData = (Data)malloc(sizeof(struct data));
    novaData->ano = ano;
    novaData->mes = mes;
    novaData->dia = dia;
    novaData->hora = hora;
    novaData->minuto = minuto;
    return novaData;
}

// Função que aloca memória para uma data de fim e calcula e atribui os seus parametros
Data criarDataFim(Data d1, int duracao) {

    Data novaData = cloneData(d1);

    // Somar minutos e ajustar horas
    novaData->minuto += duracao;
    novaData->hora += novaData->minuto / 60;
    novaData->minuto %= 60;

    // Ajustar dias
    novaData->dia += novaData->hora / 24;
    novaData->hora %= 24;

    // Ajustar meses e anos conforme os dias
    while (novaData->dia > diasNoMes(novaData->mes, novaData->ano)) {   // enquanto dias exceder o numero maximo de dias nesse mes
        novaData->dia -= diasNoMes(novaData->mes, novaData->ano);       // decrementar aos dias o numero maximo de dias nesse mes
        novaData->mes++;                                                // incrementar o numero do mes
        if (novaData->mes > 12) {                                       // se mes exceder 12
            novaData->mes = 1;                                          // reiniciar mes (Dezembro - Janeiro)
            novaData->ano++;                                            // incrementar ano
        }
    }

    return novaData;
}

// Função que aloca memória para uma data copiando os parametros de outra data
Data cloneData(Data d1) {
    Data copiaData = (Data)malloc(sizeof(struct data));
    copiaData->ano = d1->ano;
    copiaData->mes = d1->mes;
    copiaData->dia = d1->dia;
    copiaData->hora = d1->hora;
    copiaData->minuto = d1->minuto;
    return copiaData;
}

// Função que liberta a memória alocada para uma data
void apagarData(Data data) {
    free(data);
}

// Função que retorna o valor que representa o ano de uma data
int getDataAno(Data d) {
    return d->ano;
}

// Função que retorna o valor que representa o mes de uma data
int getDataMes(Data d) {
    return d->mes;
}

// Função que retorna o valor que representa o dia de uma data
int getDataDia(Data d) {
    return d->dia;
}

// Função que retorna o valor que representa as horas de uma data
int getDataHora(Data d) {
    return d->hora;
}

// Função que retorna o valor que representa os minutos de uma data
int getDataMinuto(Data d) {
    return d->minuto;
}

// Função que retorna se uma data é igual a outra data (retorna: 1 - Sucesso | 0 - insucesso)
int compararDataIgual(Data d1, Data d2) {
    return (d1->ano == d2->ano &&
        d1->mes == d2->mes &&
        d1->dia == d2->dia &&
        d1->hora == d2->hora &&
        d1->minuto == d2->minuto);
}

// Função que retorna se uma data é igual a outra data (retorna: 1 - Sucesso | 0 - insucesso) (sem considerar horas e minutos)
int compararDataIgualDia(Data d1, Data d2) {
    return (d1->ano == d2->ano &&
        d1->mes == d2->mes &&
        d1->dia == d2->dia);
}

// Função que retorna se uma data antecede outra data (retorna: 1 - Sucesso | 0 - insucesso)
int compararDataAntecede(Data d1, Data d2) {
    if (d1->ano != d2->ano)
        return d1->ano < d2->ano;
    if (d1->mes != d2->mes)
        return d1->mes < d2->mes;
    if (d1->dia != d2->dia)
        return d1->dia < d2->dia;
    if (d1->hora != d2->hora)
        return d1->hora < d2->hora;
    if (d1->minuto != d2->minuto)
        return d1->minuto < d2->minuto;
    return 0;
}

// Função que retorna se uma data antecede a outra data (retorna: 1 - Sucesso | 0 - insucesso) (sem considerar horas e minutos)
int compararDataAntecedeDia(Data d1, Data d2) {
    if (d1->ano != d2->ano)
        return d1->ano <= d2->ano;
    if (d1->mes != d2->mes)
        return d1->mes <= d2->mes;
    if (d1->dia != d2->dia)
        return d1->dia <= d2->dia;
    return 0;
}

// Função que retorna se uma data encontra-se dentro de outra data (retorna: 1 - Sucesso | 0 - Insucesso)
int compararDataDentroData(Data dataInicio, Data dataFim, Data dataConsulta) {
    return (!compararDataAntecede(dataConsulta, dataInicio) && compararDataAntecede(dataConsulta, dataFim)) ||
        (compararDataIgual(dataInicio, dataConsulta) && compararDataIgual(dataFim, dataConsulta));
}

// Função que retorna se uma data encontra-se dentro de outra data (retorna: 1 - Sucesso | 0 - Insucesso) (sem considerar horas e minutos)
int compararDataDentroDataDia(Data dataInicio, Data dataFim, Data dataConsulta) {
    return !compararDataAntecedeDia(dataConsulta, dataInicio) && !compararDataAntecedeDia(dataFim, dataConsulta);
}

// Função que imprime os atributos de uma data para a consola
void printData(Data d) {
    printf("%04d/%02d/%02d %02d:%02d\n",
        getDataAno(d), getDataMes(d), getDataDia(d),
        getDataHora(d), getDataMinuto(d));
}

