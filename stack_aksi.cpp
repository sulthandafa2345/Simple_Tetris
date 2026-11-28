#include "stack_aksi.h"

void createStack(StackAksi &S) {
    S.top = NULL;
    S.count = 0;
}

bool isEmptyStack(const StackAksi &S) {
    return S.top == NULL;
}

void pushAksi(StackAksi &S, InfoAksi x) {
    // Jika sudah mencapai batas 4 aksi, buang elemen paling bawah stack
    if (S.count >= MAX_UNDO) {
        adrStack prev = NULL;
        adrStack curr = S.top;
        while (curr->next != NULL) {
            prev = curr;
            curr = curr->next;
        }
        if (prev != NULL) {
            prev->next = NULL;
            delete curr;
            S.count--;
        }
    }

    adrStack P = new ElmStack;
    P->info = x;
    P->next = S.top;
    S.top = P;
    S.count++;
}

void popAksi(StackAksi &S, InfoAksi &x) {
    if (!isEmptyStack(S)) {
        adrStack P = S.top;
        x = P->info;
        S.top = S.top->next;
        delete P;
        S.count--;
    }
}

void clearStack(StackAksi &S) {
    InfoAksi temp;
    while (!isEmptyStack(S)) {
        popAksi(S, temp);
    }
}

void catatKeadaanSebelumAksi(StackAksi &S, const BalokAktif &b, string namaAksi, int &noAksi) {
    InfoAksi a;
    a.nomorAksi = noAksi++;
    a.jenisAksi = namaAksi;
    a.posXBefore = b.posX;
    a.posYBefore = b.posY;
    a.rotasiBefore = b.rotasi;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            a.bentukBefore[r][c] = b.bentuk[r][c];

    pushAksi(S, a);
}

void undoAksiTerakhir(StackAksi &S, GameState &gs) {
    if (isEmptyStack(S)) {
        cout << "[Info] Stack Undo kosong (maks 4 langkah atau balok baru muncul).\n";
        return;
    }
    InfoAksi a;
    popAksi(S, a);

    // Validasi keamanan posisi sebelum mengembalikan balok
    if (!cekTabrakan(gs, a.bentukBefore, a.posXBefore, a.posYBefore)) {
        gs.aktif.posX = a.posXBefore;
        gs.aktif.posY = a.posYBefore;
        gs.aktif.rotasi = a.rotasiBefore;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                gs.aktif.bentuk[r][c] = a.bentukBefore[r][c];
        cout << "[Undo] Berhasil membatalkan aksi: " << a.jenisAksi << "\n";
    } else {
        cout << "[Undo Ditolak] Posisi sebelumnya tertahan oleh blok di papan.\n";
    }
}
