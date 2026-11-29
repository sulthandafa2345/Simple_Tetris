
#ifndef TREE_CLEAR_H
#define TREE_CLEAR_H

#include "board.h"

struct NodeClear {
    int tahap;
    int jumlahBarisDihapus;
    bool adaBarisPenuh;
    bool isTerminal;

    NodeClear *kiri;
    NodeClear *kanan;
};

struct TreeClear {
    NodeClear *root;
    int jumlahTahap;
};

void initTreeClear(TreeClear &tree);
void hapusTreeClear(TreeClear &tree);

NodeClear* alokasiNodeClear(int tahap, bool adaBarisPenuh,
                            int jumlahBarisDihapus, bool isTerminal);

int prosesChainLineClear(GameState &gs, TreeClear &tree);

void tampilkanTreeClear(const TreeClear &tree);

#endif
