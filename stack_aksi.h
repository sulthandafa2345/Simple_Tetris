#ifndef STACK_AKSI_H
#define STACK_AKSI_H

#include <iostream>
#include <string>
#include "board.h"
using namespace std;

const int MAX_UNDO = 4;

struct InfoAksi {
    int nomorAksi;
    string jenisAksi;
    int posXBefore;
    int posYBefore;
    int rotasiBefore;
    int bentukBefore[4][4];
};

typedef struct ElmStack *adrStack;
struct ElmStack {
    InfoAksi info;
    adrStack next;
};

struct StackAksi {
    adrStack top;
    int count;
};

void createStack(StackAksi &S);
bool isEmptyStack(const StackAksi &S);
void pushAksi(StackAksi &S, InfoAksi x);
void popAksi(StackAksi &S, InfoAksi &x);
void clearStack(StackAksi &S);
void catatKeadaanSebelumAksi(StackAksi &S, const BalokAktif &b, string namaAksi, int &noAksi);
void undoAksiTerakhir(StackAksi &S, GameState &gs);

#endif
