#ifndef QUEUE_BALOK_H
#define QUEUE_BALOK_H

#include <iostream>
#include <cstdlib>
using namespace std;

struct InfoBalok {
    int idBalok;
    char jenis;
    int poinDasar;
};

typedef struct ElmQueue *adrQueue;
struct ElmQueue {
    InfoBalok info;
    adrQueue next;
};

struct QueueBalok {
    adrQueue head;
    adrQueue tail;
    int jumlah;
};

void createQueue(QueueBalok &Q);
bool isEmptyQueue(const QueueBalok &Q);
adrQueue alokasiQueue(InfoBalok x);
void enqueueBalok(QueueBalok &Q, InfoBalok x);
void dequeueBalok(QueueBalok &Q, InfoBalok &x);
InfoBalok generateBalokAcak(int &counterId);
void initAntreanAwal(QueueBalok &Q, int &counterId);
void tampilkanAntrean(const QueueBalok &Q);

#endif
