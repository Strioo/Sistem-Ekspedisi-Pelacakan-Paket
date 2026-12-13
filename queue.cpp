#include "queue.h"
#include <iostream>
#include <iomanip>

using namespace std;

void initQueue(QueueAntrean &q) {
    q.front = nullptr;
    q.rear  = nullptr;
    q.jumlah = 0;
}

bool isQueueEmpty(const QueueAntrean &q) {
    return q.front == nullptr;
}

void enqueuePaket(QueueAntrean &q, const string &noResi) {
    QueueNode* baru = new QueueNode{noResi, nullptr};
    if (isQueueEmpty(q)) {
        q.front = q.rear = baru;
    } else {
        q.rear->next = baru;
        q.rear = baru;
    }
    q.jumlah++;
}

bool dequeuePaket(QueueAntrean &q, string &resiOut) {
    if (isQueueEmpty(q)) return false;

    QueueNode* temp = q.front;
    resiOut = temp->noResi;
    q.front = q.front->next;
    if (q.front == nullptr) {
        q.rear = nullptr;
    }
    delete temp;
    q.jumlah--;
    return true;
}

bool peekAntrean(const QueueAntrean &q, string &resiOut) {
    if (isQueueEmpty(q)) return false;
    resiOut = q.front->noResi;
    return true;
}

bool hapusResiDariQueue(QueueAntrean &q, const string &noResi) {
    if (isQueueEmpty(q)) return false;

    QueueNode* curr = q.front;
    QueueNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->noResi == noResi) {
            if (prev == nullptr) {
                q.front = curr->next;
            } else {
                prev->next = curr->next;
            }
            if (curr == q.rear) {
                q.rear = prev;
            }
            delete curr;
            q.jumlah--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void tampilkanAntrean(const QueueAntrean &q, const BSTPaket &tree) {
    if (isQueueEmpty(q)) {
        cout << "  [INFO] Antrean sortir gudang saat ini kosong.\n";
        return;
    }

    cout << "  Urutan Antrean Gudang (FRONT -> REAR), Total: " << q.jumlah << " paket\n";
    cetakHeaderTabelPaket();
    QueueNode* curr = q.front;
    while (curr != nullptr) {
        BSTNode* node = searchByResi(tree, curr->noResi);
        if (node != nullptr) {
            cetakBarisTabelPaket(node->data);
        }
        curr = curr->next;
    }
    cetakFooterTabelPaket();
}

void freeQueue(QueueAntrean &q) {
    while (q.front != nullptr) {
        QueueNode* temp = q.front;
        q.front = q.front->next;
        delete temp;
    }
    q.rear = nullptr;
    q.jumlah = 0;
}

