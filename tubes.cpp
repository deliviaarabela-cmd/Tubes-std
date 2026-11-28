#include <iostream>
#include "tubes.h"

using namespace std;

void buatTas(Tas &t) {
    t.head = nullptr;
}

bool tasKosong(const Tas &t) {
    return t.head == nullptr;
}

void tambahItem(Tas &t, Item dataBaru) {
    NodeItem* baru = new NodeItem;
    baru->info = dataBaru;
    baru->next = nullptr;

    if (tasKosong(t)) {
        t.head = baru;
    } else {
        NodeItem* bantu = t.head;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
}

NodeItem* cariItem(const Tas &t, int id) {
    NodeItem* bantu = t.head;
    while (bantu != nullptr) {
        if (bantu->info.id == id) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return nullptr;
}

bool ubahEfekItem(Tas &t, int id, int efekBaru) {
    NodeItem* ketemu = cariItem(t, id);
    if (ketemu == nullptr) {
        return false;
    }
    ketemu->info.efek = efekBaru;
    return true;
}

bool hapusItem(Tas &t, int id) {
    if (tasKosong(t)) {
        return false;
    }

    if (t.head->info.id == id) {
        NodeItem* hapus = t.head;
        t.head = t.head->next;
        delete hapus;
        return true;
    }

    NodeItem* prev = t.head;
    while (prev->next != nullptr && prev->next->info.id != id) {
        prev = prev->next;
    }

    if (prev->next == nullptr) {
        return false;
    }

    NodeItem* hapus = prev->next;
    prev->next = hapus->next;
    delete hapus;
    return true;
}

void lihatTas(const Tas &t) {
    if (tasKosong(t)) {
        cout << "Tas masih kosong.\n";
        return;
    }

    cout << "\n=== ISI TAS (SLL) ===\n";
    NodeItem* bantu = t.head;
    while (bantu != nullptr) {
        cout << "- ID " << bantu->info.id
             << " | " << bantu->info.nama
             << " | Tipe: " << bantu->info.tipe
             << " | Efek: " << bantu->info.efek
             << " | Berat: " << bantu->info.berat << "\n";
        bantu = bantu->next;
    }
}

int pakaiHeal(Tas &t, int hp, int maxHp) {
    if (tasKosong(t)) {
        cout << "Tas kosong, tidak ada item heal.\n";
        return hp;
    }

    NodeItem* prev = nullptr;
    NodeItem* bantu = t.head;
    while (bantu != nullptr && bantu->info.tipe != "Heal") {
        prev = bantu;
        bantu = bantu->next;
    }

    if (bantu == nullptr) {
        cout << "Tidak ada item tipe Heal di tas.\n";
        return hp;
    }

    int hpBaru = hp + bantu->info.efek;
    if (hpBaru > maxHp) {
        hpBaru = maxHp;
    }

    cout << "Pakai " << bantu->info.nama << " (+" << bantu->info.efek
         << " HP). HP: " << hp << " -> " << hpBaru << "\n";

    if (prev == nullptr) {
        t.head = bantu->next;
    } else {
        prev->next = bantu->next;
    }
    delete bantu;
    return hpBaru;
}

int totalBeratTas(const Tas &t) {
    int total = 0;
    NodeItem* bantu = t.head;
    while (bantu != nullptr) {
        total += bantu->info.berat;
        bantu = bantu->next;
    }
    return total;
}

void buatAntrean(AntreanRevive &q) {
    q.front = nullptr;
    q.rear = nullptr;
}

bool antreanKosong(const AntreanRevive &q) {
    return q.front == nullptr;
}

void masukAntrean(AntreanRevive &q, PasienRevive dataBaru) {
    NodeAntrean* baru = new NodeAntrean;
    baru->info = dataBaru;
    baru->next = nullptr;

    if (antreanKosong(q)) {
        q.front = baru;
        q.rear = baru;
    } else {
        q.rear->next = baru;
        q.rear = baru;
    }
}

bool keluarAntrean(AntreanRevive &q, PasienRevive &dataKeluar) {
    if (antreanKosong(q)) {
        return false;
    }

    NodeAntrean* hapus = q.front;
    dataKeluar = hapus->info;
    q.front = q.front->next;
    if (q.front == nullptr) {
        q.rear = nullptr;
    }
    delete hapus;
    return true;
}

void lihatAntrean(const AntreanRevive &q) {
    if (antreanKosong(q)) {
        cout << "Antrean revive kosong.\n";
        return;
    }

    cout << "\n=== ANTREAN REVIVE (QUEUE) ===\n";
    NodeAntrean* bantu = q.front;
    int no = 1;
    while (bantu != nullptr) {
        cout << no++ << ". [ID " << bantu->info.idPemain << "] "
             << bantu->info.namaPemain
             << " (HP Knock: " << bantu->info.hpSaatKnock << ")\n";
        bantu = bantu->next;
    }
}

bool prosesReviveTerdepan(AntreanRevive &q, int hpPemulihan) {
    PasienRevive diproses;
    if (!keluarAntrean(q, diproses)) {
        cout << "Tidak ada anggota yang perlu di-revive.\n";
        return false;
    }

    int hpBangkit = diproses.hpSaatKnock + hpPemulihan;
    cout << "Revive berhasil! " << diproses.namaPemain
         << " bangun dengan HP: " << diproses.hpSaatKnock
         << " -> " << hpBangkit << "\n";
    return true;
}

int jumlahAntreanRevive(const AntreanRevive &q) {
    int jumlah = 0;
    NodeAntrean* bantu = q.front;
    while (bantu != nullptr) {
        jumlah++;
        bantu = bantu->next;
    }
    return jumlah;
}

void buatSquad(SquadMLL &s) {
    s.head = nullptr;
}

bool squadKosong(const SquadMLL &s) {
    return s.head == nullptr;
}

void tambahAnggota(SquadMLL &s, int idPemain, string namaPemain, string senjataUtama, int baseDamage) {
    
}

AnggotaSquad* cariAnggota(const SquadMLL &s, int idPemain) {
    
}

bool tambahAttachment(SquadMLL &s, int idPemain, int idAtt, string namaAtt, int bonusDamage) {
    
}

bool hapusAttachment(SquadMLL &s, int idPemain, int idAtt) {
   
}

void lihatSquad(const SquadMLL &s) {
    
}

int hitungDamageAnggota(const SquadMLL &s, int idPemain) {
  
}

bool pindahAttachment(SquadMLL &s, int idAsal, int idTujuan, int idAtt) {
   
}
