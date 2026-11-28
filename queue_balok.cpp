#include "queue_balok.h"

void createQueue(QueueBalok &Q) {
    Q.head = NULL;
    Q.tail = NULL;
    Q.jumlah = 0;
}

bool isEmptyQueue(const QueueBalok &Q) {
    return Q.head == NULL;
}

adrQueue alokasiQueue(InfoBalok x) {
    adrQueue P = new ElmQueue;
    P->info = x;
    P->next = NULL;
    return P;
}

void enqueueBalok(QueueBalok &Q, InfoBalok x) {
    adrQueue P = alokasiQueue(x);
    if (isEmptyQueue(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
    Q.jumlah++;
}

void dequeueBalok(QueueBalok &Q, InfoBalok &x) {
    if (!isEmptyQueue(Q)) {
        adrQueue P = Q.head;
        x = P->info;
        Q.head = Q.head->next;
        if (Q.head == NULL) Q.tail = NULL;
        delete P;
        Q.jumlah--;
    }
}

InfoBalok generateBalokAcak(int &counterId) {
    char daftarJenis[5] = {'I', 'O', 'T', 'L', 'Z'};
    int daftarPoin[5] = {50, 30, 40, 40, 40};
    int idx = rand() % 5;

    InfoBalok b;
    b.idBalok = counterId++;
    b.jenis = daftarJenis[idx];
    b.poinDasar = daftarPoin[idx];
    return b;
}

void initAntreanAwal(QueueBalok &Q, int &counterId) {
    createQueue(Q);
    for (int i = 0; i < 5; i++) {
        enqueueBalok(Q, generateBalokAcak(counterId));
    }
}

void tampilkanAntrean(const QueueBalok &Q) {
    cout << "Antrean Balok (Queue FIFO): ";
    adrQueue P = Q.head;
    int urutan = 1;
    while (P != NULL) {
        cout << urutan << ".[" << P->info.jenis << "] ";
        P = P->next;
        urutan++;
    }
    cout << "\n";
}
