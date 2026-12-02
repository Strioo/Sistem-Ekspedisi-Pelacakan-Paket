#include "stack.h"
#include <iostream>
#include <iomanip>

using namespace std;

void initAllStacks(StackTruk &st, StackLog &sl, StackUndo &su) {
    st.top = nullptr;
    st.totalBerat = 0.0;
    st.jumlahPaket = 0;

    sl.top = nullptr;
    sl.jumlah = 0;

    su.top = nullptr;
}

bool bisaMuatKeTruk(const StackTruk &st, double beratPaket) {
    return (st.totalBerat + beratPaket) <= MAX_BEBAN_TRUK + 1e-9;
}

bool pushKeTruk(StackTruk &st, const string &noResi, double berat) {
    if (!bisaMuatKeTruk(st, berat)) {
        return false;
    }
    TrukNode* baru = new TrukNode{noResi, berat, st.top};
    st.top = baru;
    st.totalBerat += berat;
    st.jumlahPaket++;
    return true;
}

bool popDariTruk(StackTruk &st, string &resiOut) {
    if (st.top == nullptr) return false;

    TrukNode* temp = st.top;
    resiOut = temp->noResi;
    st.totalBerat -= temp->beratSnapshot;
    if (st.totalBerat < 0.0) st.totalBerat = 0.0; // Cegah -0.0 floating point
    st.jumlahPaket--;
    st.top = st.top->next;
    delete temp;
    return true;
}

void tampilkanIsiTruk(const StackTruk &st, const BSTPaket &tree) {
    double sisa = MAX_BEBAN_TRUK - st.totalBerat;
    if (sisa < 0.0) sisa = 0.0;

    int persen = static_cast<int>((st.totalBerat / MAX_BEBAN_TRUK) * 20.0 + 0.5);
    if (persen > 20) persen = 20;

    cout << "  Kapasitas Bak Truk : [";
    for (int i = 0; i < 20; ++i) {
        cout << (i < persen ? '#' : '-');
    }
    cout << "] " << fixed << setprecision(1) << st.totalBerat
         << " / " << MAX_BEBAN_TRUK << " kg (Sisa: " << sisa << " kg)\n";
    cout << "  Jumlah Paket       : " << st.jumlahPaket << " paket\n\n";

    if (st.top == nullptr) {
        cout << "  [INFO] Bak truk saat ini kosong.\n";
        return;
    }

    cout << "  Susunan Muatan (TOP / Pintu Belakang -> BOTTOM):\n";
    cetakHeaderTabelPaket();
    TrukNode* curr = st.top;
    while (curr != nullptr) {
        BSTNode* node = searchByResi(tree, curr->noResi);
        if (node != nullptr) {
            cetakBarisTabelPaket(node->data);
        }
        curr = curr->next;
    }
    cetakFooterTabelPaket();
}

void pushLog(StackLog &sl, const string &aksi, const string &detail) {
    string pesan = "[" + aksi + "] " + detail;
    LogNode* baru = new LogNode{pesan, sl.top};
    sl.top = baru;
    sl.jumlah++;
}

void tampilkanLog(const StackLog &sl, int batasTampil) {
    if (sl.top == nullptr) {
        cout << "  [INFO] Belum ada riwayat aktivitas.\n";
        return;
    }

    cout << "  Menampilkan maksimal " << batasTampil << " aktivitas terbaru (Total: " << sl.jumlah << "):\n";
    cout << "  ----------------------------------------------------------------------\n";
    LogNode* curr = sl.top;
    int no = 1;
    while (curr != nullptr && no <= batasTampil) {
        cout << "  " << setw(2) << right << no << ". " << curr->pesanLog << "\n";
        curr = curr->next;
        no++;
    }
    cout << "  ----------------------------------------------------------------------\n";
}

void pushUndo(StackUndo &su, const Paket &p) {
    UndoNode* baru = new UndoNode{p, su.top};
    su.top = baru;
}

bool popUndo(StackUndo &su, Paket &paketOut) {
    if (su.top == nullptr) return false;
    UndoNode* temp = su.top;
    paketOut = temp->dataBackup;
    su.top = su.top->next;
    delete temp;
    return true;
}

void freeAllStacks(StackTruk &st, StackLog &sl, StackUndo &su) {
    while (st.top != nullptr) {
        TrukNode* temp = st.top;
        st.top = st.top->next;
        delete temp;
    }
    st.totalBerat = 0.0;
    st.jumlahPaket = 0;

    while (sl.top != nullptr) {
        LogNode* temp = sl.top;
        sl.top = sl.top->next;
        delete temp;
    }
    sl.jumlah = 0;

    while (su.top != nullptr) {
        UndoNode* temp = su.top;
        su.top = su.top->next;
        delete temp;
    }
}

