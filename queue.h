#ifndef QUEUE_H
#define QUEUE_H

#include "models.h"
#include "bst.h"

struct QueueNode {
    string noResi;        // Menyimpan referensi kunci unik paket pada BST
    QueueNode* next;
};

struct QueueAntrean {
    QueueNode* front = nullptr;
    QueueNode* rear  = nullptr;
    int jumlah       = 0;
};

// Inisialisasi & Status
void initQueue(QueueAntrean &q);
bool isQueueEmpty(const QueueAntrean &q);

// Operasi FIFO Utama
void enqueuePaket(QueueAntrean &q, const string &noResi);
bool dequeuePaket(QueueAntrean &q, string &resiOut);
bool peekAntrean(const QueueAntrean &q, string &resiOut);

// Sinkronisasi & Tampilan
bool hapusResiDariQueue(QueueAntrean &q, const string &noResi);
void tampilkanAntrean(const QueueAntrean &q, const BSTPaket &tree);
void freeQueue(QueueAntrean &q);

#endif

