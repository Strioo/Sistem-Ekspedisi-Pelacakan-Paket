#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "models.h"

using namespace std;

const int MAX_KOTA   = 30;
const int INF_JARAK  = 1000000000;

struct EdgeNode {
    int tujuanIdx;
    int jarakKm;
    EdgeNode* next;
};

struct VertexKota {
    string namaKota;
    EdgeNode* headEdge = nullptr;
};

struct GraphKota {
    VertexKota daftarKota[MAX_KOTA];
    int jumlahKota = 0;
};

struct StatistikGraph {
    int    jumlahKota   = 0;
    int    jumlahJalur  = 0;
    string kotaHub;
    int    derajatHub   = 0;
    string kotaTerdekat;
    int    jarakTerdekat = 0;
    string kotaTerjauh;
    int    jarakTerjauh = 0;
    bool   adaRute      = false;
};

void initGraph(GraphKota &g);
void freeGraph(GraphKota &g);

int  cariIndexKota(const GraphKota &g, const string &nama);
bool cekEdgeAda(const GraphKota &g, int idxA, int idxB);
bool tambahKota(GraphKota &g, const string &nama);
bool tambahJalur(GraphKota &g, const string &kotaA, const string &kotaB, int jarakKm);
bool hapusJalur(GraphKota &g, const string &kotaA, const string &kotaB);

void tampilPetaKota(const GraphKota &g);

int    cariRuteTerpendek(const GraphKota &g, const string &asal,
                         const string &tujuan, bool cetak);
double hitungOngkir(const GraphKota &g, const string &tujuan,
                    double berat, const string &layanan);

int            hitungJumlahJalur(const GraphKota &g);
StatistikGraph hitungStatistikGraph(const GraphKota &g);

#endif
