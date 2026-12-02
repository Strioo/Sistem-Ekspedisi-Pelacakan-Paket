#ifndef STACK_H
#define STACK_H

#include "models.h"
#include "bst.h"

// Stack 1: Simulasi Muatan Bak Truk (LIFO dengan batas beban)
struct TrukNode {
    string noResi;
    double beratSnapshot; // Menyimpan berat saat dimuat untuk kontrol kapasitas cepat
    TrukNode* next;
};

struct StackTruk {
    TrukNode* top      = nullptr;
    double totalBerat  = 0.0;
    int jumlahPaket    = 0;
};

// Stack 2: Riwayat Aktivitas Sistem (Log Terbaru di Atas)
struct LogNode {
    string pesanLog;
    LogNode* next;
};

struct StackLog {
    LogNode* top = nullptr;
    int jumlah   = 0;
};

// Stack 3: Penampung Backup Paket Terhapus (Fitur Undo)
struct UndoNode {
    Paket dataBackup;
    UndoNode* next;
};

struct StackUndo {
    UndoNode* top = nullptr;
};

// Inisialisasi & Pembersihan Memori
void initAllStacks(StackTruk &st, StackLog &sl, StackUndo &su);
void freeAllStacks(StackTruk &st, StackLog &sl, StackUndo &su);

// Operasi Stack 1: Bak Truk (LIFO)
bool bisaMuatKeTruk(const StackTruk &st, double beratPaket);
bool pushKeTruk(StackTruk &st, const string &noResi, double berat);
bool popDariTruk(StackTruk &st, string &resiOut);
void tampilkanIsiTruk(const StackTruk &st, const BSTPaket &tree);

// Operasi Stack 2: Log Aktivitas
void pushLog(StackLog &sl, const string &aksi, const string &detail);
void tampilkanLog(const StackLog &sl, int batasTampil = 15);

// Operasi Stack 3: Undo Hapus Paket
void pushUndo(StackUndo &su, const Paket &p);
bool popUndo(StackUndo &su, Paket &paketOut);

#endif

