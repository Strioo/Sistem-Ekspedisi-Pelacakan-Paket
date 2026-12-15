#include "bst.h"
#include <iostream>
#include <iomanip>
#include <cctype>

using namespace std;

// --- HELPER INTERNAL (PRIVATE) ---

static string toLowerStr(const string &s) {
    string res = s;
    for (size_t i = 0; i < res.length(); ++i) {
        res[i] = static_cast<char>(tolower(static_cast<unsigned char>(res[i])));
    }
    return res;
}

static string formatRupiah(double nilai) {
    long long val = static_cast<long long>(nilai + 0.5);
    string s = to_string(val);
    string out = "";
    int count = 0;
    for (int i = static_cast<int>(s.length()) - 1; i >= 0; --i) {
        out = s[i] + out;
        count++;
        if (count % 3 == 0 && i != 0) {
            out = "." + out;
        }
    }
    return "Rp " + out;
}

static string potongTeks(const string &s, size_t maxLen) {
    if (s.length() <= maxLen) return s;
    return s.substr(0, maxLen - 2) + "..";
}

// --- HELPER FORMAT TABEL PAKET ---

void cetakHeaderTabelPaket() {
    cout << "+--------+---------------+---------------+------------+---------+--------+------------+----------------+\n";
    cout << "| " << left << setw(6)  << "RESI"
         << " | " << left << setw(13) << "PENGIRIM"
         << " | " << left << setw(13) << "PENERIMA"
         << " | " << left << setw(10) << "TUJUAN"
         << " | " << left << setw(7)  << "LAYANAN"
         << " | " << right << setw(6) << "BERAT"
         << " | " << right << setw(10) << "ONGKIR"
         << " | " << left << setw(14) << "STATUS" << " |\n";
    cout << "+--------+---------------+---------------+------------+---------+--------+------------+----------------+\n";
}

void cetakBarisTabelPaket(const Paket &p) {
    cout << "| " << left << setw(6)  << potongTeks(p.noResi, 6)
         << " | " << left << setw(13) << potongTeks(p.pengirim, 13)
         << " | " << left << setw(13) << potongTeks(p.penerima, 13)
         << " | " << left << setw(10) << potongTeks(p.kotaTujuan, 10)
         << " | " << left << setw(7)  << potongTeks(p.layanan, 7)
         << " | " << right << setw(4) << fixed << setprecision(1) << p.berat << "kg"
         << " | " << right << setw(10) << formatRupiah(p.ongkir)
         << " | " << left << setw(14) << potongTeks(p.status, 14) << " |\n";
}

void cetakFooterTabelPaket() {
    cout << "+--------+---------------+---------------+------------+---------+--------+------------+----------------+\n";
}

// --- INISIALISASI & PEMBERSIHAN MEMORI ---

void initBST(BSTPaket &tree) {
    tree.root = nullptr;
}

static void freeBSTRec(BSTNode* node) {
    if (node == nullptr) return;
    freeBSTRec(node->left);
    freeBSTRec(node->right);
    delete node;
}

void freeBST(BSTPaket &tree) {
    freeBSTRec(tree.root);
    tree.root = nullptr;
}

// --- OPERASI CRUD & PENCARIAN CEPAT ---

static bool insertRec(BSTNode* &node, const Paket &p) {
    if (node == nullptr) {
        node = new BSTNode{p, nullptr, nullptr};
        return true;
    }
    if (p.noResi < node->data.noResi) {
        return insertRec(node->left, p);
    } else if (p.noResi > node->data.noResi) {
        return insertRec(node->right, p);
    }
    return false; // Duplikat noResi
}

bool insertPaket(BSTPaket &tree, const Paket &p) {
    return insertRec(tree.root, p);
}

BSTNode* searchByResi(const BSTPaket &tree, const string &resi) {
    BSTNode* curr = tree.root;
    while (curr != nullptr) {
        if (resi == curr->data.noResi) {
            return curr;
        } else if (resi < curr->data.noResi) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return nullptr;
}

bool updatePaket(BSTPaket &tree, const string &resi, const Paket &baru) {
    BSTNode* target = searchByResi(tree, resi);
    if (target == nullptr) return false;
    target->data = baru;
    target->data.noResi = resi; // Pastikan primary key tidak berubah
    return true;
}

bool updateStatusPaket(BSTPaket &tree, const string &resi, const string &status) {
    BSTNode* target = searchByResi(tree, resi);
    if (target == nullptr) return false;
    target->data.status = status;
    return true;
}

static BSTNode* deleteRec(BSTNode* node, const string &resi, Paket &deletedOut, bool &berhasil) {
    if (node == nullptr) {
        berhasil = false;
        return nullptr;
    }

    if (resi < node->data.noResi) {
        node->left = deleteRec(node->left, resi, deletedOut, berhasil);
    } else if (resi > node->data.noResi) {
        node->right = deleteRec(node->right, resi, deletedOut, berhasil);
    } else {
        berhasil = true;
        deletedOut = node->data;

        // Kasus 1 & 2: 0 anak atau 1 anak
        if (node->left == nullptr) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == nullptr) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }

        // Kasus 3: 2 anak -> cari Inorder Successor (minimum di sub-pohon kanan)
        BSTNode* succ = node->right;
        while (succ->left != nullptr) {
            succ = succ->left;
        }
        node->data = succ->data;
        Paket dummyPaket;
        bool dummyFlag = false;
        node->right = deleteRec(node->right, succ->data.noResi, dummyPaket, dummyFlag);
    }
    return node;
}

bool deletePaket(BSTPaket &tree, const string &resi, Paket &deletedOut) {
    bool berhasil = false;
    tree.root = deleteRec(tree.root, resi, deletedOut, berhasil);
    return berhasil;
}

// --- 4 METODE TRAVERSAL ---

void viewInorder(BSTNode* root) {
    if (root == nullptr) return;
    viewInorder(root->left);
    cetakBarisTabelPaket(root->data);
    viewInorder(root->right);
}

void viewPreorder(BSTNode* root) {
    if (root == nullptr) return;
    cetakBarisTabelPaket(root->data);
    viewPreorder(root->left);
    viewPreorder(root->right);
}

void viewPostorder(BSTNode* root) {
    if (root == nullptr) return;
    viewPostorder(root->left);
    viewPostorder(root->right);
    cetakBarisTabelPaket(root->data);
}

// Queue bantu internal untuk Level Order (BFS) agar independen dari queue.h
struct BFSQueueNode {
    BSTNode* treeNode;
    BFSQueueNode* next;
};

void viewLevelOrder(const BSTPaket &tree) {
    if (tree.root == nullptr) return;

    BFSQueueNode* qFront = new BFSQueueNode{tree.root, nullptr};
    BFSQueueNode* qRear  = qFront;

    while (qFront != nullptr) {
        BFSQueueNode* temp = qFront;
        BSTNode* curr = temp->treeNode;
        qFront = qFront->next;
        if (qFront == nullptr) qRear = nullptr;
        delete temp;

        cetakBarisTabelPaket(curr->data);

        if (curr->left != nullptr) {
            BFSQueueNode* baru = new BFSQueueNode{curr->left, nullptr};
            if (qRear == nullptr) {
                qFront = qRear = baru;
            } else {
                qRear->next = baru;
                qRear = baru;
            }
        }
        if (curr->right != nullptr) {
            BFSQueueNode* baru = new BFSQueueNode{curr->right, nullptr};
            if (qRear == nullptr) {
                qFront = qRear = baru;
            } else {
                qRear->next = baru;
                qRear = baru;
            }
        }
    }
}

// --- PENCARIAN MULTI-KRITERIA ---

static void searchPengirimRec(BSTNode* node, const string &kwLower, int &count) {
    if (node == nullptr) return;
    searchPengirimRec(node->left, kwLower, count);
    if (toLowerStr(node->data.pengirim).find(kwLower) != string::npos) {
        cetakBarisTabelPaket(node->data);
        count++;
    }
    searchPengirimRec(node->right, kwLower, count);
}

int searchByPengirim(const BSTPaket &tree, const string &keyword) {
    int count = 0;
    cetakHeaderTabelPaket();
    searchPengirimRec(tree.root, toLowerStr(keyword), count);
    cetakFooterTabelPaket();
    return count;
}

static void searchKotaRec(BSTNode* node, const string &kotaLower, int &count) {
    if (node == nullptr) return;
    searchKotaRec(node->left, kotaLower, count);
    if (toLowerStr(node->data.kotaTujuan) == kotaLower) {
        cetakBarisTabelPaket(node->data);
        count++;
    }
    searchKotaRec(node->right, kotaLower, count);
}

int searchByKota(const BSTPaket &tree, const string &kota) {
    int count = 0;
    cetakHeaderTabelPaket();
    searchKotaRec(tree.root, toLowerStr(kota), count);
    cetakFooterTabelPaket();
    return count;
}

static void searchLayananRec(BSTNode* node, const string &layananLower, int &count) {
    if (node == nullptr) return;
    searchLayananRec(node->left, layananLower, count);
    if (toLowerStr(node->data.layanan) == layananLower) {
        cetakBarisTabelPaket(node->data);
        count++;
    }
    searchLayananRec(node->right, layananLower, count);
}

int searchByLayanan(const BSTPaket &tree, const string &layanan) {
    int count = 0;
    cetakHeaderTabelPaket();
    searchLayananRec(tree.root, toLowerStr(layanan), count);
    cetakFooterTabelPaket();
    return count;
}

// --- STATISTIKA DASAR & HELPER ---

struct StatAkumulator {
    int total = 0;
    int cntReguler = 0, cntExpress = 0, cntKargo = 0;
    int cntAntrean = 0, cntTruk = 0, cntTerkirim = 0;
    double sumBerat = 0.0;
    double sumOngkir = 0.0;
    bool adaData = false;
    Paket maxBerat, minBerat, maxOngkir, minOngkir;
};

static void kumpulkanStatRec(BSTNode* node, StatAkumulator &acc) {
    if (node == nullptr) return;
    kumpulkanStatRec(node->left, acc);

    const Paket &p = node->data;
    acc.total++;
    acc.sumBerat += p.berat;
    acc.sumOngkir += p.ongkir;

    if (p.layanan == "Reguler") acc.cntReguler++;
    else if (p.layanan == "Express") acc.cntExpress++;
    else if (p.layanan == "Kargo") acc.cntKargo++;

    if (p.status == STATUS_ANTREAN) acc.cntAntrean++;
    else if (p.status == STATUS_TRUK) acc.cntTruk++;
    else if (p.status == STATUS_TERKIRIM) acc.cntTerkirim++;

    if (!acc.adaData) {
        acc.maxBerat = acc.minBerat = acc.maxOngkir = acc.minOngkir = p;
        acc.adaData = true;
    } else {
        if (p.berat > acc.maxBerat.berat) acc.maxBerat = p;
        if (p.berat < acc.minBerat.berat) acc.minBerat = p;
        if (p.ongkir > acc.maxOngkir.ongkir) acc.maxOngkir = p;
        if (p.ongkir < acc.minOngkir.ongkir) acc.minOngkir = p;
    }

    kumpulkanStatRec(node->right, acc);
}

void tampilkanStatistikaBST(const BSTPaket &tree) {
    StatAkumulator acc;
    kumpulkanStatRec(tree.root, acc);

    if (!acc.adaData) {
        cout << "  [INFO] Belum ada data paket di dalam BST.\n";
        return;
    }

    double avgBerat = acc.sumBerat / acc.total;
    double avgOngkir = acc.sumOngkir / acc.total;

    cout << "  [1. COUNTING & DISTRIBUSI]\n";
    cout << "  Total Paket Terdaftar : " << acc.total << " paket\n";
    cout << "  Per Layanan           : Reguler (" << acc.cntReguler
         << ") | Express (" << acc.cntExpress
         << ") | Kargo (" << acc.cntKargo << ")\n";
    cout << "  Per Status            : Antrean Gudang (" << acc.cntAntrean
         << ") | Dimuat di Truk (" << acc.cntTruk
         << ") | Terkirim (" << acc.cntTerkirim << ")\n\n";

    cout << "  [2. MINIMUM & MAXIMUM]\n";
    cout << fixed << setprecision(1);
    cout << "  Paket Terberat        : " << acc.maxBerat.noResi << " - " << acc.maxBerat.berat
         << " kg (Tujuan: " << acc.maxBerat.kotaTujuan << ", " << acc.maxBerat.layanan << ")\n";
    cout << "  Paket Teringan        : " << acc.minBerat.noResi << " - " << acc.minBerat.berat
         << " kg (Tujuan: " << acc.minBerat.kotaTujuan << ", " << acc.minBerat.layanan << ")\n";
    cout << "  Ongkir Termahal       : " << acc.maxOngkir.noResi << " - " << formatRupiah(acc.maxOngkir.ongkir)
         << " (Tujuan: " << acc.maxOngkir.kotaTujuan << ", " << acc.maxOngkir.layanan << ")\n";
    cout << "  Ongkir Termurah       : " << acc.minOngkir.noResi << " - " << formatRupiah(acc.minOngkir.ongkir)
         << " (Tujuan: " << acc.minOngkir.kotaTujuan << ", " << acc.minOngkir.layanan << ")\n\n";

    cout << "  [3. RATA-RATA & AGREGASI]\n";
    cout << "  Total Berat Keseluruhan : " << fixed << setprecision(1) << acc.sumBerat << " kg"
         << "  | Rata-rata Berat  : " << fixed << setprecision(2) << avgBerat << " kg\n";
    cout << "  Total Nilai Ongkir      : " << formatRupiah(acc.sumOngkir)
         << " | Rata-rata Ongkir : " << formatRupiah(avgOngkir) << "\n";
}

static int hitungTotalRec(BSTNode* node) {
    if (node == nullptr) return 0;
    return 1 + hitungTotalRec(node->left) + hitungTotalRec(node->right);
}

int hitungTotalPaket(const BSTPaket &tree) {
    return hitungTotalRec(tree.root);
}
