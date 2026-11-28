#ifndef BOARD_H
#define BOARD_H

#include <iostream>
using namespace std;

const int BARIS_ARENA = 12;
const int KOLOM_ARENA = 8;
const int TARGET_SKOR = 500;
const int TARGET_BARIS = 5;

struct BalokAktif {
    int id;
    char jenis;
    int bentuk[4][4];
    int posX;
    int posY;
    int rotasi;
    int poinDasar;
};

struct GameState {
    int arena[BARIS_ARENA][KOLOM_ARENA];
    BalokAktif aktif;
    int skor;
    int totalBarisHapus;
    bool isMenang;
    bool isGameOver;
};

void initGameState(GameState &gs);
void setBentukBalok(BalokAktif &b, int id, char jenis, int poin);
bool cekTabrakan(const GameState &gs, int bentukUji[4][4], int nextX, int nextY);
void putarMatriksBalok(int asal[4][4], int hasil[4][4]);
void kunciBalokKeArena(GameState &gs);
void hapusSatuBaris(GameState &gs, int barisTarget);
int prosesHapusBarisPenuh(GameState &gs);
void cekStatusAkhir(GameState &gs);
void tampilkanArena(const GameState &gs, int jumlahUndo);

#endif
