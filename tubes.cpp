#include <iostream>
#include "tubes.h"

using namespace std;

void buatTas(Tas &t) {
    t.head = nullptr;
}

bool tasKosong(const Tas &t) {
    return (t.head == nullptr);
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
    NodeItem* curr = t.head->next;
    while (curr != nullptr) {
        if (curr->info.id == id) {
            prev->next = curr->next;
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void lihatTas(const Tas &t) {
    if (tasKosong(t)) {
        cout << ">> Tas masih kosong!" << endl;
        return;
    }

    cout << "--------------------------------------------------------" << endl;
    cout << "ID\tNama Item\t\tTipe\tEfek\tBerat" << endl;
    cout << "--------------------------------------------------------" << endl;
    NodeItem* bantu = t.head;
    while (bantu != nullptr) {
        cout << bantu->info.id << "\t"
             << bantu->info.nama << "\t\t"
             << bantu->info.tipe << "\t"
             << bantu->info.efek << "\t"
             << bantu->info.berat << endl;
        bantu = bantu->next;
    }
    cout << "--------------------------------------------------------" << endl;
}

int pakaiHeal(Tas &t, int hp, int maxHp) {
    if (hp >= maxHp) {
        cout << ">> HP sudah penuh (" << hp << "/" << maxHp << ")!" << endl;
        return hp;
    }

    NodeItem* bantu = t.head;
    while (bantu != nullptr) {
        if (bantu->info.tipe == "Heal" || bantu->info.tipe == "heal") {
            int idDipakai = bantu->info.id;
            string namaDipakai = bantu->info.nama;
            int pemulihan = bantu->info.efek;

            hp += pemulihan;
            if (hp > maxHp) {
                hp = maxHp;
            }

            hapusItem(t, idDipakai);
            cout << ">> Menggunakan " << namaDipakai << " (+" << pemulihan
                 << " HP). HP sekarang: " << hp << "/" << maxHp << endl;
            return hp;
        }
        bantu = bantu->next;
    }

    cout << ">> Tidak ada item tipe Heal di dalam tas!" << endl;
    return hp;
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
    return (q.front == nullptr);
}

void masukAntrean(AntreanRevive &q, PemainKnock data) {
    NodeRevive* baru = new NodeRevive;
    baru->info = data;
    baru->next = nullptr;

    if (antreanKosong(q)) {
        q.front = baru;
        q.rear = baru;
    } else {
        q.rear->next = baru;
        q.rear = baru;
    }
}

bool keluarAntrean(AntreanRevive &q, PemainKnock &dataKeluar) {
    if (antreanKosong(q)) {
        return false;
    }

    NodeRevive* hapus = q.front;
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
        cout << ">> Tidak ada anggota squad yang sedang knock." << endl;
        return;
    }

    cout << "--------------------------------------------------------" << endl;
    cout << "Urutan\tID\tNama Pemain\tHP Knock" << endl;
    cout << "--------------------------------------------------------" << endl;
    NodeRevive* bantu = q.front;
    int no = 1;
    while (bantu != nullptr) {
        cout << no << "\t"
             << bantu->info.idPemain << "\t"
             << bantu->info.namaPemain << "\t\t"
             << bantu->info.hpKnock << endl;
        bantu = bantu->next;
        no++;
    }
    cout << "--------------------------------------------------------" << endl;
}

bool prosesReviveTerdepan(AntreanRevive &q, int hpPemulihan) {
    PemainKnock pemain;
    if (!keluarAntrean(q, pemain)) {
        return false;
    }

    int hpAkhir = pemain.hpKnock + hpPemulihan;
    cout << ">> BERHASIL REVIVE: " << pemain.namaPemain
         << " (ID: " << pemain.idPemain << ") bangkit kembali dengan HP: "
         << hpAkhir << endl;
    return true;
}

int jumlahAntreanRevive(const AntreanRevive &q) {
    int jumlah = 0;
    NodeRevive* bantu = q.front;
    while (bantu != nullptr) {
        jumlah++;
        bantu = bantu->next;
    }
    return jumlah;
}

void buatSquad(SquadMLL &s) {
    s.first = nullptr;
}

bool squadKosong(const SquadMLL &s) {
    return (s.first == nullptr);
}

void tambahAnggota(SquadMLL &s, AnggotaSquad data) {
    NodeAnggota* baru = new NodeAnggota;
    baru->info = data;
    baru->firstAtt = nullptr;
    baru->next = nullptr;

    if (squadKosong(s)) {
        s.first = baru;
    } else {
        NodeAnggota* bantu = s.first;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
}

NodeAnggota* cariAnggota(const SquadMLL &s, int idPemain) {
    NodeAnggota* bantu = s.first;
    while (bantu != nullptr) {
        if (bantu->info.idPemain == idPemain) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return nullptr;
}

bool tambahAttachment(SquadMLL &s, int idPemain, Attachment dataAtt) {
    NodeAnggota* anggota = cariAnggota(s, idPemain);
    if (anggota == nullptr) {
        return false;
    }

    NodeAttachment* baru = new NodeAttachment;
    baru->info = dataAtt;
    baru->next = nullptr;

    if (anggota->firstAtt == nullptr) {
        anggota->firstAtt = baru;
    } else {
        NodeAttachment* bantu = anggota->firstAtt;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
    return true;
}

bool hapusAttachment(SquadMLL &s, int idPemain, int idAtt) {
    NodeAnggota* anggota = cariAnggota(s, idPemain);
    if (anggota == nullptr || anggota->firstAtt == nullptr) {
        return false;
    }

    if (anggota->firstAtt->info.idAtt == idAtt) {
        NodeAttachment* hapus = anggota->firstAtt;
        anggota->firstAtt = anggota->firstAtt->next;
        delete hapus;
        return true;
    }

    NodeAttachment* prev = anggota->firstAtt;
    NodeAttachment* curr = anggota->firstAtt->next;
    while (curr != nullptr) {
        if (curr->info.idAtt == idAtt) {
            prev->next = curr->next;
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void lihatSquad(const SquadMLL &s) {
    if (squadKosong(s)) {
        cout << ">> Belum ada anggota di dalam squad." << endl;
        return;
    }

    NodeAnggota* p = s.first;
    while (p != nullptr) {
        cout << "========================================================" << endl;
        cout << "[ID: " << p->info.idPemain << "] " << p->info.namaPemain
             << " | Senjata: " << p->info.senjataUtama
             << " (Base DMG: " << p->info.baseDamage << ")" << endl;

        NodeAttachment* c = p->firstAtt;
        if (c == nullptr) {
            cout << "   -> Attachment: (Tidak ada)" << endl;
        } else {
            while (c != nullptr) {
                cout << "   -> [Att ID: " << c->info.idAtt << "] "
                     << c->info.namaAtt << " (+" << c->info.bonusDamage << " DMG)" << endl;
                c = c->next;
            }
        }
        cout << "   => Total Damage: " << hitungDamageAnggota(s, p->info.idPemain) << endl;
        p = p->next;
    }
    cout << "========================================================" << endl;
}

int hitungDamageAnggota(const SquadMLL &s, int idPemain) {
    NodeAnggota* anggota = cariAnggota(s, idPemain);
    if (anggota == nullptr) {
        return -1;
    }

    int totalDamage = anggota->info.baseDamage;
    NodeAttachment* c = anggota->firstAtt;
    while (c != nullptr) {
        totalDamage += c->info.bonusDamage;
        c = c->next;
    }
    return totalDamage;
}

bool pindahAttachment(SquadMLL &s, int idAsal, int idTujuan, int idAtt) {
    if (idAsal == idTujuan) {
        return false;
    }

    NodeAnggota* asal = cariAnggota(s, idAsal);
    NodeAnggota* tujuan = cariAnggota(s, idTujuan);
    if (asal == nullptr || tujuan == nullptr || asal->firstAtt == nullptr) {
        return false;
    }

    NodeAttachment* target = nullptr;
    if (asal->firstAtt->info.idAtt == idAtt) {
        target = asal->firstAtt;
        asal->firstAtt = asal->firstAtt->next;
    } else {
        NodeAttachment* prev = asal->firstAtt;
        NodeAttachment* curr = asal->firstAtt->next;
        while (curr != nullptr) {
            if (curr->info.idAtt == idAtt) {
                target = curr;
                prev->next = curr->next;
                break;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    if (target == nullptr) {
        return false;
    }

    target->next = nullptr;
    if (tujuan->firstAtt == nullptr) {
        tujuan->firstAtt = target;
    } else {
        NodeAttachment* bantu = tujuan->firstAtt;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = target;
    }
    return true;
}