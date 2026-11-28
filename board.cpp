#include "board.h"

void initGameState(GameState &gs) {
    for (int r = 0; r < BARIS_ARENA; r++) {
        for (int c = 0; c < KOLOM_ARENA; c++) {
            gs.arena[r][c] = 0;
        }
    }
    gs.skor = 0;
    gs.totalBarisHapus = 0;
    gs.isMenang = false;
    gs.isGameOver = false;
}

void setBentukBalok(BalokAktif &b, int id, char jenis, int poin) {
    b.id = id;
    b.jenis = jenis;
    b.poinDasar = poin;
    b.posX = 2;
    b.posY = 0;
    b.rotasi = 0;

    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            b.bentuk[r][c] = 0;

    if (jenis == 'I') {
        b.bentuk[1][0] = b.bentuk[1][1] = b.bentuk[1][2] = b.bentuk[1][3] = 1;
    } else if (jenis == 'O') {
        b.bentuk[1][1] = b.bentuk[1][2] = b.bentuk[2][1] = b.bentuk[2][2] = 1;
    } else if (jenis == 'T') {
        b.bentuk[1][1] = b.bentuk[2][0] = b.bentuk[2][1] = b.bentuk[2][2] = 1;
    } else if (jenis == 'L') {
        b.bentuk[1][2] = b.bentuk[2][0] = b.bentuk[2][1] = b.bentuk[2][2] = 1;
    } else { // 'Z'
        b.bentuk[1][0] = b.bentuk[1][1] = b.bentuk[2][1] = b.bentuk[2][2] = 1;
    }
}

bool cekTabrakan(const GameState &gs, int bentukUji[4][4], int nextX, int nextY) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (bentukUji[r][c] == 1) {
                int arenaR = nextY + r;
                int arenaC = nextX + c;
                if (arenaC < 0 || arenaC >= KOLOM_ARENA || arenaR >= BARIS_ARENA) {
                    return true; // Keluar batas dinding atau dasar
                }
                if (arenaR >= 0 && gs.arena[arenaR][arenaC] == 1) {
                    return true; // Menabrak tumpukan balok terkunci
                }
            }
        }
    }
    return false;
}

void putarMatriksBalok(int asal[4][4], int hasil[4][4]) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            hasil[c][3 - r] = asal[r][c];
        }
    }
}

void kunciBalokKeArena(GameState &gs) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (gs.aktif.bentuk[r][c] == 1) {
                int ar = gs.aktif.posY + r;
                int ac = gs.aktif.posX + c;
                if (ar >= 0 && ar < BARIS_ARENA && ac >= 0 && ac < KOLOM_ARENA) {
                    gs.arena[ar][ac] = 1;
                }
            }
        }
    }
}

void hapusSatuBaris(GameState &gs, int barisTarget) {
    for (int r = barisTarget; r > 0; r--) {
        for (int c = 0; c < KOLOM_ARENA; c++) {
            gs.arena[r][c] = gs.arena[r - 1][c];
        }
    }
    for (int c = 0; c < KOLOM_ARENA; c++) {
        gs.arena[0][c] = 0;
    }
}

int prosesHapusBarisPenuh(GameState &gs) {
    int jumlahHilang = 0;
    for (int r = BARIS_ARENA - 1; r >= 0; r--) {
        bool penuh = true;
        for (int c = 0; c < KOLOM_ARENA; c++) {
            if (gs.arena[r][c] == 0) {
                penuh = false;
                break;
            }
        }
        if (penuh) {
            hapusSatuBaris(gs, r);
            jumlahHilang++;
            r++; // Periksa ulang indeks baris yang baru turun
        }
    }
    gs.totalBarisHapus += jumlahHilang;
    gs.skor += jumlahHilang * 100;
    return jumlahHilang;
}

void cekStatusAkhir(GameState &gs) {
    if (gs.skor >= TARGET_SKOR || gs.totalBarisHapus >= TARGET_BARIS) {
        gs.isMenang = true;
    }
    for (int c = 0; c < KOLOM_ARENA; c++) {
        if (gs.arena[0][c] == 1) {
            gs.isGameOver = true;
            break;
        }
    }
}

void tampilkanArena(const GameState &gs, int jumlahUndo) {
    cout << "\n=== TETRIS CLI DASAR | Skor: " << gs.skor << "/" << TARGET_SKOR
         << " | Baris: " << gs.totalBarisHapus << "/" << TARGET_BARIS
         << " | Stack Undo: " << jumlahUndo << "/4 ===\n";

    for (int r = 0; r < BARIS_ARENA; r++) {
        cout << "| ";
        for (int c = 0; c < KOLOM_ARENA; c++) {
            bool isAktif = false;
            int relR = r - gs.aktif.posY;
            int relC = c - gs.aktif.posX;
            if (relR >= 0 && relR < 4 && relC >= 0 && relC < 4) {
                if (gs.aktif.bentuk[relR][relC] == 1) isAktif = true;
            }

            if (isAktif) cout << "@ ";
            else if (gs.arena[r][c] == 1) cout << "# ";
            else cout << ". ";
        }
        cout << "|\n";
    }
    cout << "+-----------------+\n";
}
