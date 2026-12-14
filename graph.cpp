#include "graph.h"
#include "utils.h"
#include <iostream>

using namespace std;

void initGraph(GraphKota &g) {
    g.jumlahKota = 0;
    for (int i = 0; i < MAX_KOTA; ++i) {
        g.daftarKota[i].namaKota = "";
        g.daftarKota[i].headEdge = nullptr;
    }
}

void freeGraph(GraphKota &g) {
    for (int i = 0; i < g.jumlahKota; ++i) {
        EdgeNode* cur = g.daftarKota[i].headEdge;
        while (cur != nullptr) {
            EdgeNode* hapus = cur;
            cur = cur->next;
            delete hapus;
        }
        g.daftarKota[i].headEdge = nullptr;
    }
    g.jumlahKota = 0;
}

int cariIndexKota(const GraphKota &g, const string &nama) {
    string target = toLowerStr(nama);
    for (int i = 0; i < g.jumlahKota; ++i) {
        if (toLowerStr(g.daftarKota[i].namaKota) == target) return i;
    }
    return -1;
}

bool cekEdgeAda(const GraphKota &g, int idxA, int idxB) {
    EdgeNode* cur = g.daftarKota[idxA].headEdge;
    while (cur != nullptr) {
        if (cur->tujuanIdx == idxB) return true;
        cur = cur->next;
    }
    return false;
}

bool tambahKota(GraphKota &g, const string &nama) {
    if (nama.empty()) return false;
    if (g.jumlahKota >= MAX_KOTA) return false;
    if (cariIndexKota(g, nama) != -1) return false;

    g.daftarKota[g.jumlahKota].namaKota = nama;
    g.daftarKota[g.jumlahKota].headEdge = nullptr;
    g.jumlahKota++;
    return true;
}

bool tambahJalur(GraphKota &g, const string &kotaA, const string &kotaB, int jarakKm) {
    if (jarakKm <= 0) return false;
    int idxA = cariIndexKota(g, kotaA);
    int idxB = cariIndexKota(g, kotaB);
    if (idxA == -1 || idxB == -1 || idxA == idxB) return false;
    if (cekEdgeAda(g, idxA, idxB)) return false;

    EdgeNode* edgeAB = new EdgeNode{idxB, jarakKm, g.daftarKota[idxA].headEdge};
    g.daftarKota[idxA].headEdge = edgeAB;

    EdgeNode* edgeBA = new EdgeNode{idxA, jarakKm, g.daftarKota[idxB].headEdge};
    g.daftarKota[idxB].headEdge = edgeBA;

    return true;
}

static bool lepasEdge(GraphKota &g, int idxAsal, int idxTujuan) {
    EdgeNode* prev = nullptr;
    EdgeNode* cur  = g.daftarKota[idxAsal].headEdge;
    while (cur != nullptr) {
        if (cur->tujuanIdx == idxTujuan) {
            if (prev == nullptr) g.daftarKota[idxAsal].headEdge = cur->next;
            else                 prev->next = cur->next;
            delete cur;
            return true;
        }
        prev = cur;
        cur  = cur->next;
    }
    return false;
}

bool hapusJalur(GraphKota &g, const string &kotaA, const string &kotaB) {
    int idxA = cariIndexKota(g, kotaA);
    int idxB = cariIndexKota(g, kotaB);
    if (idxA == -1 || idxB == -1 || idxA == idxB) return false;
    if (!cekEdgeAda(g, idxA, idxB)) return false;

    lepasEdge(g, idxA, idxB);
    lepasEdge(g, idxB, idxA);
    return true;
}

void tampilPetaKota(const GraphKota &g) {
    cout << "\n  === PETA JARINGAN KOTA (Adjacency List) ===\n";
    if (g.jumlahKota == 0) {
        cout << "  (Belum ada kota terdaftar)\n";
        return;
    }
    for (int i = 0; i < g.jumlahKota; ++i) {
        cout << "  " << g.daftarKota[i].namaKota;
        if (g.daftarKota[i].namaKota == KOTA_PUSAT) cout << " [GUDANG PUSAT]";
        cout << " -> ";

        EdgeNode* edge = g.daftarKota[i].headEdge;
        if (edge == nullptr) cout << "(belum ada jalur)";
        while (edge != nullptr) {
            cout << g.daftarKota[edge->tujuanIdx].namaKota
                 << " (" << edge->jarakKm << " km)";
            edge = edge->next;
            if (edge != nullptr) cout << ", ";
        }
        cout << "\n";
    }
}

int cariRuteTerpendek(const GraphKota &g, const string &asal, const string &tujuan, bool cetak) {
    int idxAsal   = cariIndexKota(g, asal);
    int idxTujuan = cariIndexKota(g, tujuan);
    if (idxAsal == -1 || idxTujuan == -1) return -1;

    int dist[MAX_KOTA];
    bool visited[MAX_KOTA];
    int parent[MAX_KOTA];

    for (int i = 0; i < g.jumlahKota; ++i) {
        dist[i] = INF_JARAK;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[idxAsal] = 0;

    for (int step = 0; step < g.jumlahKota; ++step) {
        int u = -1;
        int minDist = INF_JARAK;
        for (int i = 0; i < g.jumlahKota; ++i) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1 || u == idxTujuan) break;
        visited[u] = true;

        EdgeNode* edge = g.daftarKota[u].headEdge;
        while (edge != nullptr) {
            int v = edge->tujuanIdx;
            if (!visited[v] && dist[u] + edge->jarakKm < dist[v]) {
                dist[v] = dist[u] + edge->jarakKm;
                parent[v] = u;
            }
            edge = edge->next;
        }
    }

    if (dist[idxTujuan] >= INF_JARAK) {
        if (cetak) {
            cout << "  [INFO] Tidak ada rute yang menghubungkan "
                 << g.daftarKota[idxAsal].namaKota << " ke "
                 << g.daftarKota[idxTujuan].namaKota << ".\n";
        }
        return -1;
    }

    if (cetak) {
        int rute[MAX_KOTA];
        int panjang = 0;
        for (int cur = idxTujuan; cur != -1; cur = parent[cur]) {
            rute[panjang++] = cur;
        }

        cout << "  Rute terpendek : ";
        for (int i = panjang - 1; i >= 0; --i) {
            cout << g.daftarKota[rute[i]].namaKota;
            if (i > 0) cout << " -> ";
        }
        cout << "\n  Total jarak    : " << dist[idxTujuan] << " km\n";
    }
    return dist[idxTujuan];
}

double hitungOngkir(const GraphKota &g, const string &tujuan, double berat, const string &layanan) {
    int jarak = cariRuteTerpendek(g, KOTA_PUSAT, tujuan, false);
    if (jarak < 0) return -1.0;

    string lay = toLowerStr(layanan);
    double tarifKm = TARIF_KM_REGULER;
    double tarifKg = TARIF_KG_REGULER;

    if (lay == "express") {
        tarifKm = TARIF_KM_EXPRESS;
        tarifKg = TARIF_KG_EXPRESS;
    } else if (lay == "kargo") {
        tarifKm = TARIF_KM_KARGO;
        tarifKg = TARIF_KG_KARGO;
    }

    return (jarak * tarifKm) + (berat * tarifKg);
}

int hitungJumlahJalur(const GraphKota &g) {
    int total = 0;
    for (int i = 0; i < g.jumlahKota; ++i) {
        for (EdgeNode* e = g.daftarKota[i].headEdge; e != nullptr; e = e->next) total++;
    }
    return total / 2;
}

StatistikGraph hitungStatistikGraph(const GraphKota &g) {
    StatistikGraph s;
    s.jumlahKota  = g.jumlahKota;
    s.jumlahJalur = hitungJumlahJalur(g);

    for (int i = 0; i < g.jumlahKota; ++i) {
        int derajat = 0;
        for (EdgeNode* e = g.daftarKota[i].headEdge; e != nullptr; e = e->next) derajat++;
        if (derajat > s.derajatHub) {
            s.derajatHub = derajat;
            s.kotaHub = g.daftarKota[i].namaKota;
        }
    }

    bool pertama = true;
    for (int i = 0; i < g.jumlahKota; ++i) {
        if (g.daftarKota[i].namaKota == KOTA_PUSAT) continue;
        int jarak = cariRuteTerpendek(g, KOTA_PUSAT, g.daftarKota[i].namaKota, false);
        if (jarak < 0) continue;

        if (pertama || jarak < s.jarakTerdekat) {
            s.jarakTerdekat = jarak;
            s.kotaTerdekat  = g.daftarKota[i].namaKota;
        }
        if (pertama || jarak > s.jarakTerjauh) {
            s.jarakTerjauh = jarak;
            s.kotaTerjauh  = g.daftarKota[i].namaKota;
        }
        pertama = false;
    }
    s.adaRute = !pertama;
    return s;
}
