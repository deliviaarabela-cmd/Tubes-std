#include <iostream>
#include "tubes.h"

using namespace std;

void inisialisasiDataAwal(Tas &tas, AntreanRevive &antrean, SquadMLL &squad, int &hpPemain) {
    hpPemain = 120;

    tambahItem(tas, {101, "Medkit", "Heal", 75, 4});
    tambahItem(tas, {102, "Inhaler", "Heal", 25, 1});
    tambahItem(tas, {103, "Gloo Wall", "Gloo", 100, 3});

    masukAntrean(antrean, {1, "Kelly", 20});
    masukAntrean(antrean, {2, "Maxim", 15});

    tambahAnggota(squad, {1, "Alok", "MP40", 48});
    tambahAnggota(squad, {2, "Kelly", "M1887", 95});
    tambahAnggota(squad, {3, "Hayato", "SCAR", 53});

    tambahAttachment(squad, 1, {201, "Magazine Lv3", 12});
    tambahAttachment(squad, 1, {202, "Muzzle Lv2", 8});
    tambahAttachment(squad, 3, {203, "Foregrip Lv3", 10});
}

int main() {
    Tas tas;
    AntreanRevive antrean;
    SquadMLL squad;

    buatTas(tas);
    buatAntrean(antrean);
    buatSquad(squad);

    int hpPemain = 120;
    const int MAX_HP = 200;

    inisialisasiDataAwal(tas, antrean, squad, hpPemain);

    int pilihan;
    do {
        cout << "\n============================================" << endl;
        cout << "    SIMULASI FREE FIRE (SLL + QUEUE + MLL)" << endl;
        cout << "    HP: " << hpPemain << "/" << MAX_HP
             << " | Berat Tas: " << totalBeratTas(tas)
             << " | Antrean Revive: " << jumlahAntreanRevive(antrean) << endl;
        cout << "\n============================================" << endl;
        cout << "--- BACKPACK (SLL) ---" << endl;
        cout << "1.  Tambah Item ke Tas" << endl;
        cout << "2.  Lihat Isi Tas" << endl;
        cout << "3.  Ubah Efek Item" << endl;
        cout << "4.  Hapus Item dari Tas" << endl;
        cout << "5.  Pakai Heal" << endl;
        cout << "\n--- ANTREAN REVIVE (QUEUE) ---" << endl;
        cout << "6.  Masukkan Pemain Knock ke Antrean" << endl;
        cout << "7.  Lihat Antrean Revive" << endl;
        cout << "8.  Proses Revive Terdepan" << endl;
        cout << "\n--- SQUAD & ATTACHMENT (MLL) ---" << endl;
        cout << "9.  Lihat Squad & Attachment" << endl;
        cout << "10. Tambah Attachment ke Anggota" << endl;
        cout << "11. Cek Total Damage Anggota" << endl;
        cout << "12. Pindahkan Attachment Antar Anggota" << endl;
        cout << "13. Tambah Anggota Squad Baru" << endl;
        cout << "14. Hapus Attachment dari Anggota" << endl;
        cout << "\n0.  Keluar" << endl;
        cout << "Pilih: ";
        cin >> pilihan;

        cout << endl;
        switch (pilihan) {
            case 1: {
                Item baru;
                cout << "ID Item        : "; cin >> baru.id;
                cin.ignore();
                cout << "Nama Item      : "; getline(cin, baru.nama);
                cout << "Tipe (Heal/Gloo/Ammo): "; getline(cin, baru.tipe);
                cout << "Nilai Efek     : "; cin >> baru.efek;
                cout << "Berat Item     : "; cin >> baru.berat;

                if (cariItem(tas, baru.id) != nullptr) {
                    cout << ">> Gagal: ID Item sudah digunakan!" << endl;
                } else {
                    tambahItem(tas, baru);
                    cout << ">> Item berhasil ditambahkan ke tas!" << endl;
                }
                break;
            }
            case 2:
                lihatTas(tas);
                break;
            case 3: {
                int id, efekBaru;
                cout << "Masukkan ID Item yang ingin diubah: "; cin >> id;
                cout << "Masukkan Nilai Efek baru          : "; cin >> efekBaru;
                if (ubahEfekItem(tas, id, efekBaru)) {
                    cout << ">> Efek item berhasil diperbarui!" << endl;
                } else {
                    cout << ">> Item dengan ID " << id << " tidak ditemukan." << endl;
                }
                break;
            }
            case 4: {
                int id;
                cout << "Masukkan ID Item yang ingin dihapus: "; cin >> id;
                if (hapusItem(tas, id)) {
                    cout << ">> Item berhasil dihapus dari tas!" << endl;
                } else {
                    cout << ">> Item dengan ID " << id << " tidak ditemukan." << endl;
                }
                break;
            }
            case 5:
                hpPemain = pakaiHeal(tas, hpPemain, MAX_HP);
                break;
            case 6: {
                PemainKnock pk;
                cout << "ID Pemain Knock   : "; cin >> pk.idPemain;
                cin.ignore();
                cout << "Nama Pemain Knock : "; getline(cin, pk.namaPemain);
                cout << "Sisa HP saat Knock: "; cin >> pk.hpKnock;
                masukAntrean(antrean, pk);
                cout << ">> " << pk.namaPemain << " masuk ke antrean revive!" << endl;
                break;
            }
            case 7:
                lihatAntrean(antrean);
                break;
            case 8: {
                int hpPulih;
                cout << "Jumlah HP pemulihan revive (misal 50): "; cin >> hpPulih;
                if (!prosesReviveTerdepan(antrean, hpPulih)) {
                    cout << ">> Antrean revive kosong, tidak ada yang perlu ditolong." << endl;
                }
                break;
            }
            case 9:
                lihatSquad(squad);
                break;
            case 10: {
                int idPemain;
                Attachment att;
                cout << "ID Anggota Squad tujuan : "; cin >> idPemain;
                cout << "ID Attachment baru      : "; cin >> att.idAtt;
                cin.ignore();
                cout << "Nama Attachment         : "; getline(cin, att.namaAtt);
                cout << "Bonus Damage            : "; cin >> att.bonusDamage;

                if (tambahAttachment(squad, idPemain, att)) {
                    cout << ">> Attachment berhasil dipasang!" << endl;
                } else {
                    cout << ">> Anggota squad dengan ID " << idPemain << " tidak ditemukan." << endl;
                }
                break;
            }
            case 11: {
                int idPemain;
                cout << "Masukkan ID Anggota Squad: "; cin >> idPemain;
                int totalDmg = hitungDamageAnggota(squad, idPemain);
                if (totalDmg == -1) {
                    cout << ">> Anggota squad tidak ditemukan." << endl;
                } else {
                    NodeAnggota* p = cariAnggota(squad, idPemain);
                    cout << ">> Total Damage " << p->info.namaPemain
                         << " (" << p->info.senjataUtama << ") = " << totalDmg << endl;
                }
                break;
            }
            case 12: {
                int idAsal, idTujuan, idAtt;
                cout << "ID Anggota Asal     : "; cin >> idAsal;
                cout << "ID Anggota Tujuan   : "; cin >> idTujuan;
                cout << "ID Attachment       : "; cin >> idAtt;

                if (pindahAttachment(squad, idAsal, idTujuan, idAtt)) {
                    cout << ">> Attachment berhasil dipindahkan!" << endl;
                } else {
                    cout << ">> Pemindahan gagal! Periksa kembali ID pemain asal, tujuan, atau ID attachment." << endl;
                }
                break;
            }
            case 13: {
                AnggotaSquad agt;
                cout << "ID Anggota Baru  : "; cin >> agt.idPemain;
                cin.ignore();
                cout << "Nama Anggota     : "; getline(cin, agt.namaPemain);
                cout << "Senjata Utama    : "; getline(cin, agt.senjataUtama);
                cout << "Base Damage      : "; cin >> agt.baseDamage;

                if (cariAnggota(squad, agt.idPemain) != nullptr) {
                    cout << ">> Gagal: ID Anggota sudah terdaftar!" << endl;
                } else {
                    tambahAnggota(squad, agt);
                    cout << ">> Anggota squad berhasil ditambahkan!" << endl;
                }
                break;
            }
            case 14: {
                int idPemain, idAtt;
                cout << "ID Anggota Squad : "; cin >> idPemain;
                cout << "ID Attachment    : "; cin >> idAtt;
                if (hapusAttachment(squad, idPemain, idAtt)) {
                    cout << ">> Attachment berhasil dilepas/dihapus!" << endl;
                } else {
                    cout << ">> Gagal menghapus: ID anggota atau attachment tidak ditemukan." << endl;
                }
                break;
            }
            case 0:
                cout << "Keluar dari simulasi. Terima kasih!" << endl;
                break;
            default:
                cout << ">> Pilihan menu tidak valid!" << endl;
        }
    } while (pilihan != 0);

    return 0;
}