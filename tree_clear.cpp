#include "tree_clear.h"

NodeClear* alokasiNodeClear(int tahap, bool adaBarisPenuh,
                            int jumlahBarisDihapus, bool isTerminal) {
    NodeClear *node = new NodeClear;

    node->tahap = tahap;
    node->adaBarisPenuh = adaBarisPenuh;
    node->jumlahBarisDihapus = jumlahBarisDihapus;
    node->isTerminal = isTerminal;
    node->kiri = NULL;
    node->kanan = NULL;

    return node;
}

void initTreeClear(TreeClear &tree) {
    tree.root = NULL;
    tree.jumlahTahap = 0;
}

void hapusNodeClear(NodeClear *node) {
    if (node != NULL) {
        hapusNodeClear(node->kiri);
        hapusNodeClear(node->kanan);
        delete node;
    }
}

void hapusTreeClear(TreeClear &tree) {
    hapusNodeClear(tree.root);
    tree.root = NULL;
    tree.jumlahTahap = 0;
}

int hapusSemuaBarisPenuh(GameState &gs) {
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
            r++;
        }
    }

    return jumlahHilang;
}

void gravitasiKolom(GameState &gs) {
    for (int c = 0; c < KOLOM_ARENA; c++) {
        int posisiTujuan = BARIS_ARENA - 1;
        for (int r = BARIS_ARENA - 1; r >= 0; r--) {
            if (gs.arena[r][c] == 1) {
                gs.arena[posisiTujuan][c] = 1;
                if (posisiTujuan != r) {
                    gs.arena[r][c] = 0;
                }
                posisiTujuan--;
            }
        }
        for (int r = posisiTujuan; r >= 0; r--) {
            gs.arena[r][c] = 0;
        }
    }
}

int prosesChainLineClear(GameState &gs, TreeClear &tree) {
    hapusTreeClear(tree);

    int totalBarisHilang = 0;
    int tahap = 1;

    NodeClear *nodeSaatIni = NULL;

    while (true) {
        int jumlahHilang = hapusSemuaBarisPenuh(gs);
        bool adaBarisPenuh = (jumlahHilang > 0);
        NodeClear *nodeBaru = alokasiNodeClear(
            tahap, adaBarisPenuh, jumlahHilang, false
        );

        if (tree.root == NULL) {
            tree.root = nodeBaru;
        } else {
            nodeSaatIni->kiri = nodeBaru;
        }

        nodeSaatIni = nodeBaru;
        tree.jumlahTahap++;

        if (adaBarisPenuh) {
            totalBarisHilang += jumlahHilang;

            gs.skor += jumlahHilang * 100;
            gs.totalBarisHapus += jumlahHilang;
            gravitasiKolom(gs);

            tahap++;
        } else {
            NodeClear *terminal = alokasiNodeClear(
                tahap, false, 0, true
            );

            nodeSaatIni->kanan = terminal;
            break;
        }
    }

    return totalBarisHilang;
}

void tampilkanNodeClear(const NodeClear *node) {
    if (node == NULL) {
        return;
    }

    if (node->isTerminal) {
        cout << "  -> TERMINAL: Proses chain clear selesai.\n";
        return;
    }

    cout << "Tahap " << node->tahap << ": ";

    if (node->adaBarisPenuh) {
        cout << "YA, ditemukan "
             << node->jumlahBarisDihapus
             << " baris penuh.\n";

        cout << "  -> Cabang kiri: lanjut ke tahap berikutnya.\n";
        tampilkanNodeClear(node->kiri);
    } else {
        cout << "TIDAK, tidak ditemukan baris penuh.\n";
        cout << "  -> Cabang kanan: proses selesai.\n";
        tampilkanNodeClear(node->kanan);
    }
}

void tampilkanTreeClear(const TreeClear &tree) {
    cout << "\n=== RIWAYAT TREE CHAIN LINE CLEAR ===\n";

    if (tree.root == NULL) {
        cout << "Tree masih kosong.\n";
        return;
    }

    tampilkanNodeClear(tree.root);

    cout << "Jumlah tahap pemeriksaan: "
         << tree.jumlahTahap << endl;
}
