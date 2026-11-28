#include <iostream>
#include <ctime>
#include "board.h"
#include "queue_balok.h"
#include "stack_aksi.h"

using namespace std;

int main() {
    srand(time(0));

    GameState gs;
    QueueBalok antrean;
    StackAksi riwayatUndo;
    int counterIdBalok = 1;
    int counterAksi = 1;

    initGameState(gs);
    initAntreanAwal(antrean, counterIdBalok);
    createStack(riwayatUndo);

    bool perluBalokBaru = true;
    int pilihan = -1;

    while (!gs.isMenang && !gs.isGameOver && pilihan != 0) {
        if (perluBalokBaru) {
            InfoBalok berikut;
            dequeueBalok(antrean, berikut);
            enqueueBalok(antrean, generateBalokAcak(counterIdBalok));

            setBentukBalok(gs.aktif, berikut.idBalok, berikut.jenis, berikut.poinDasar);
            clearStack(riwayatUndo);
            perluBalokBaru = false;

            if (cekTabrakan(gs, gs.aktif.bentuk, gs.aktif.posX, gs.aktif.posY)) {
                gs.isGameOver = true;
                break;
            }
        }

        tampilkanArena(gs, riwayatUndo.count);
        tampilkanAntrean(antrean);
        cout << "Menu: [1] Kiri  [2] Kanan  [3] Putar  [4] Turun  [5] Jatuhkan  [6] Undo  [0] Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        bool aksiValid = false;

        if (pilihan == 1) { // Geser Kiri
            if (!cekTabrakan(gs, gs.aktif.bentuk, gs.aktif.posX - 1, gs.aktif.posY)) {
                catatKeadaanSebelumAksi(riwayatUndo, gs.aktif, "GESER_KIRI", counterAksi);
                gs.aktif.posX--;
                aksiValid = true;
            } else {
                cout << "[Tertahan] Tidak bisa geser kiri!\n";
            }
        } else if (pilihan == 2) { // Geser Kanan
            if (!cekTabrakan(gs, gs.aktif.bentuk, gs.aktif.posX + 1, gs.aktif.posY)) {
                catatKeadaanSebelumAksi(riwayatUndo, gs.aktif, "GESER_KANAN", counterAksi);
                gs.aktif.posX++;
                aksiValid = true;
            } else {
                cout << "[Tertahan] Tidak bisa geser kanan!\n";
            }
        } else if (pilihan == 3) { // Putar 90 Derajat
            int tempBentuk[4][4];
            putarMatriksBalok(gs.aktif.bentuk, tempBentuk);
            if (!cekTabrakan(gs, tempBentuk, gs.aktif.posX, gs.aktif.posY)) {
                catatKeadaanSebelumAksi(riwayatUndo, gs.aktif, "PUTAR", counterAksi);
                for (int r = 0; r < 4; r++)
                    for (int c = 0; c < 4; c++)
                        gs.aktif.bentuk[r][c] = tempBentuk[r][c];
                gs.aktif.rotasi = (gs.aktif.rotasi + 1) % 4;
                aksiValid = true;
            } else {
                cout << "[Tertahan] Ruang tidak cukup untuk memutar balok!\n";
            }
        } else if (pilihan == 4) { // Turun 1 Baris
            catatKeadaanSebelumAksi(riwayatUndo, gs.aktif, "TURUN", counterAksi);
            aksiValid = true;
        } else if (pilihan == 5) { // Hard Drop
            while (!cekTabrakan(gs, gs.aktif.bentuk, gs.aktif.posX, gs.aktif.posY + 1)) {
                gs.aktif.posY++;
            }
            kunciBalokKeArena(gs);
            gs.skor += gs.aktif.poinDasar;
            prosesHapusBarisPenuh(gs);
            cekStatusAkhir(gs);
            perluBalokBaru = true;
        } else if (pilihan == 6) { // Undo
            undoAksiTerakhir(riwayatUndo, gs);
        }

        // Gravitasi otomatis turun 1 baris setelah aksi valid [1..4]
        if (aksiValid) {
            if (!cekTabrakan(gs, gs.aktif.bentuk, gs.aktif.posX, gs.aktif.posY + 1)) {
                gs.aktif.posY++;
            } else {
                kunciBalokKeArena(gs);
                gs.skor += gs.aktif.poinDasar;
                prosesHapusBarisPenuh(gs);
                cekStatusAkhir(gs);
                perluBalokBaru = true;
            }
        }
    }


    tampilkanArena(gs, riwayatUndo.count);
    if (gs.isMenang) cout << "\n=== SELAMAT! ANDA MENAMATKAN GAME TETRIS (STAGE CLEAR)! ===\n";
    else if (gs.isGameOver) cout << "\n=== GAME OVER! TUMPUKAN BALOK MENCAPAI PUNCAK ARENA ===\n";
    else cout << "\n=== PERMAINAN DIHENTIKAN ===\n";

    return 0;
}
