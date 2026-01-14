#ifndef __DATA_H__
#define __DATA_H__

typedef struct data* Data;

Data criarData(int, int, int, int, int);
Data criarDataFim(Data, int);
Data cloneData(Data);
void apagarData(Data);

int getDataAno(Data);
int getDataMes(Data);
int getDataDia(Data);
int getDataHora(Data);
int getDataMinuto(Data);

int compararDataIgual(Data, Data);
int compararDataIgualDia(Data, Data);
int compararDataAntecede(Data, Data);
int compararDataAntecedeDia(Data, Data);
int compararDataDentroData(Data, Data, Data);
int compararDataDentroDataDia(Data, Data, Data);

void printData(Data);

#endif

