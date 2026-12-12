#ifndef TUBES_H
#define TUBES_H
#include <iostream>
#include <string>

using namespace std;

struct Item {
    int id;
    string nama;
    string tipe;
    int efek;
    int berat;
};

struct NodeItem {
    Item info;
    NodeItem* next;
};

struct Tas {
    NodeItem* head;
};

void buatTas(Tas &t);
bool tasKosong(const Tas &t);
void tambahItem(Tas &t, Item dataBaru);
NodeItem* cariItem(const Tas &t, int id);
bool ubahEfekItem(Tas &t, int id, int efekBaru);
bool hapusItem(Tas &t, int id);
void lihatTas(const Tas &t);
int pakaiHeal(Tas &t, int hp, int maxHp);
int totalBeratTas(const Tas &t);

struct PemainKnock {
    int idPemain;
    string namaPemain;
    int hpKnock;
};

struct NodeRevive {
    PemainKnock info;
    NodeRevive* next;
};

struct AntreanRevive {
    NodeRevive* front;
    NodeRevive* rear;
};

void buatAntrean(AntreanRevive &q);
bool antreanKosong(const AntreanRevive &q);
void masukAntrean(AntreanRevive &q, PemainKnock data);
bool keluarAntrean(AntreanRevive &q, PemainKnock &dataKeluar);
void lihatAntrean(const AntreanRevive &q);
bool prosesReviveTerdepan(AntreanRevive &q, int hpPemulihan);
int jumlahAntreanRevive(const AntreanRevive &q);

struct Attachment {
    int idAtt;
    string namaAtt;
    int bonusDamage;
};

struct NodeAttachment {
    Attachment info;
    NodeAttachment* next;
};

struct AnggotaSquad {
    int idPemain;
    string namaPemain;
    string senjataUtama;
    int baseDamage;
};

struct NodeAnggota {
    AnggotaSquad info;
    NodeAttachment* firstAtt;
    NodeAnggota* next;
};

struct SquadMLL {
    NodeAnggota* first;
};

void buatSquad(SquadMLL &s);
bool squadKosong(const SquadMLL &s);
void tambahAnggota(SquadMLL &s, AnggotaSquad data);
NodeAnggota* cariAnggota(const SquadMLL &s, int idPemain);
bool tambahAttachment(SquadMLL &s, int idPemain, Attachment dataAtt);
bool hapusAttachment(SquadMLL &s, int idPemain, int idAtt);
void lihatSquad(const SquadMLL &s);
int hitungDamageAnggota(const SquadMLL &s, int idPemain);
bool pindahAttachment(SquadMLL &s, int idAsal, int idTujuan, int idAtt);

#endif