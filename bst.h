#ifndef BST_H
#define BST_H

#include "models.h"

struct BSTNode {
    Paket data;
    BSTNode* left;
    BSTNode* right;
};

struct BSTPaket {
    BSTNode* root = nullptr;
};

// Inisialisasi & Pembersihan Memori
void initBST(BSTPaket &tree);
void freeBST(BSTPaket &tree);

// Operasi CRUD & Pencarian Cepat
bool insertPaket(BSTPaket &tree, const Paket &p);
BSTNode* searchByResi(const BSTPaket &tree, const string &resi);
bool updatePaket(BSTPaket &tree, const string &resi, const Paket &baru);
bool updateStatusPaket(BSTPaket &tree, const string &resi, const string &status);
bool deletePaket(BSTPaket &tree, const string &resi, Paket &deletedOut);

// 4 Metode Traversal (Inorder, Preorder, Postorder, Level Order)
void viewInorder(BSTNode* root);
void viewPreorder(BSTNode* root);
void viewPostorder(BSTNode* root);
void viewLevelOrder(const BSTPaket &tree);

// Pencarian Multi-Kriteria (Case-Insensitive)
int searchByPengirim(const BSTPaket &tree, const string &keyword);
int searchByKota(const BSTPaket &tree, const string &kota);
int searchByLayanan(const BSTPaket &tree, const string &layanan);

// Statistika Dasar & Helper
void tampilkanStatistikaBST(const BSTPaket &tree);
int hitungTotalPaket(const BSTPaket &tree);

// Helper Format Tabel (dapat dipakai lintas modul jika diperlukan)
void cetakHeaderTabelPaket();
void cetakBarisTabelPaket(const Paket &p);
void cetakFooterTabelPaket();

#endif
