#include <iostream>
#include <string>
#include "tim.h"
#include "turnamen.h"
#include "relasi.h"
using namespace std;

// Membaca input angka dari pengguna. Kalau bukan angka, minta ulang
// supaya menu tidak error saat salah ketik. Kalau input habis (EOF),
// kembalikan 0 agar program bisa berhenti dengan aman.
int inputAngka(string label) {
    int nilai;
    cout << label;
    while (!(cin >> nilai)) {
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus berupa angka. " << label;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

// Membaca satu baris teks (boleh mengandung spasi).
string inputTeks(string label) {
    string teks;
    cout << label;
    getline(cin, teks);
    return teks;
}

// Membaca ID yang wajib diisi. Kalau kosong, tampilkan pesan dan minta
// ulang. Kalau input habis (EOF), kembalikan false agar menu berhenti aman.
bool inputId(string label, string &id) {
    id = inputTeks(label);
    while (id.empty() && !cin.eof()) {
        cout << "ID tidak boleh kosong." << endl;
        id = inputTeks(label);
    }

    if (id.empty()) {
        cout << "Input habis, operasi dibatalkan." << endl;
        return false;
    }
    return true;
}

// Mengisi beberapa tim, turnamen, dan relasi awal supaya program
// langsung bisa dites tanpa input manual.
void isiDataDummy(ListTim &listTim, ListTurnamen &listTurnamen, ListRelasi &listRelasi) {
    Tim t;
    t.idTim = "T01";
    t.namaTim = "OG";
    t.region = "Eropa";
    t.jumlahPemain = 5;
    insertLastTim(listTim, alokasiTim(t));

    t.idTim = "T02";
    t.namaTim = "Team Spirit";
    t.region = "Eropa";
    t.jumlahPemain = 5;
    insertLastTim(listTim, alokasiTim(t));

    t.idTim = "T03";
    t.namaTim = "BOOM Esports";
    t.region = "Asia Tenggara";
    t.jumlahPemain = 4;
    insertLastTim(listTim, alokasiTim(t));

    t.idTim = "T04";
    t.namaTim = "TNC Predator";
    t.region = "Asia Tenggara";
    t.jumlahPemain = 5;
    insertLastTim(listTim, alokasiTim(t));

    Turnamen tr;
    tr.idTurnamen = "TR01";
    tr.namaTurnamen = "The International";
    tr.format = "Double Elimination";
    tr.prizePool = "640 Miliar";
    tr.mataUang = "Rupiah";
    tr.kuotaTim = 3;
    insertLastTurnamen(listTurnamen, alokasiTurnamen(tr));

    tr.idTurnamen = "TR02";
    tr.namaTurnamen = "ESL One";
    tr.format = "Single Elimination";
    tr.prizePool = "16 Miliar";
    tr.mataUang = "Rupiah";
    tr.kuotaTim = 2;
    insertLastTurnamen(listTurnamen, alokasiTurnamen(tr));

    tr.idTurnamen = "TR03";
    tr.namaTurnamen = "DreamLeague";
    tr.format = "Round Robin";
    tr.prizePool = "8 Miliar";
    tr.mataUang = "Rupiah";
    tr.kuotaTim = 2;
    insertLastTurnamen(listTurnamen, alokasiTurnamen(tr));

    InfoRelasi info;
    info.tanggalDaftar = "2026-11-01";
    info.status = "Lolos";
    info.peringkat = 1;
    insertRelasi(listRelasi, listTim, listTurnamen, "T01", "TR01", info);

    info.tanggalDaftar = "2026-11-02";
    info.status = "Terdaftar";
    info.peringkat = 0;
    insertRelasi(listRelasi, listTim, listTurnamen, "T02", "TR01", info);
}

// Menampilkan menu utama.
void tampilMenu() {
    cout << endl;
    cout << "=========================================" << endl;
    cout << "  PENDATAAN TIM & TURNAMEN DOTA 2" << endl;
    cout << "=========================================" << endl;
    cout << "1. Tambah Tim" << endl;
    cout << "2. Cari Tim" << endl;
    cout << "3. Tampilkan Semua Tim" << endl;
    cout << "4. Daftarkan Tim ke Turnamen" << endl;
    cout << "5. Tambah Turnamen" << endl;
    cout << "6. Cari Turnamen" << endl;
    cout << "7. Tampilkan Semua Turnamen" << endl;
    cout << "8. Cek Relasi Tim & Turnamen" << endl;
    cout << "9. Hapus Tim" << endl;
    cout << "10. Hapus Turnamen" << endl;
    cout << "11. Hapus Relasi" << endl;
    cout << "12. Tampilkan Turnamen dari Tim" << endl;
    cout << "13. Tampilkan Tim dari Turnamen" << endl;
    cout << "14. Hitung Turnamen dari Tim" << endl;
    cout << "15. Hitung Tim di Turnamen" << endl;
    cout << "16. Hitung Turnamen tanpa Tim" << endl;
    cout << "17. Tampilkan Setiap Tim beserta Turnamen" << endl;
    cout << "18. Tampilkan Setiap Turnamen beserta Tim" << endl;
    cout << "19. Hitung Tim tanpa Turnamen" << endl;
    cout << "20. Edit Relasi" << endl;
    cout << "0. Keluar" << endl;
}

int main() {
    ListTim listTim;
    ListTurnamen listTurnamen;
    ListRelasi listRelasi;

    createListTim(listTim);
    createListTurnamen(listTurnamen);
    createListRelasi(listRelasi);
    isiDataDummy(listTim, listTurnamen, listRelasi);

    int pilihan;
    do {
        tampilMenu();
        pilihan = inputAngka("Pilihan: ");

        if (pilihan == 1) {
            // Tambah tim baru di akhir list.
            Tim t;
            string idTim;
            if (inputId("ID Tim: ", idTim)) {
                t.idTim = idTim;
                if (findTim(listTim, t.idTim) != NULL) {
                    cout << "Gagal: ID tim sudah dipakai." << endl;
                } else {
                    t.namaTim = inputTeks("Nama Tim: ");
                    t.region = inputTeks("Region: ");

                    // Jumlah pemain harus minimal 1. Kalau input habis (EOF),
                    // loop berhenti supaya program tidak berputar tanpa henti.
                    t.jumlahPemain = inputAngka("Jumlah Pemain: ");
                    while (t.jumlahPemain < 1 && !cin.eof()) {
                        cout << "Jumlah pemain minimal 1." << endl;
                        t.jumlahPemain = inputAngka("Jumlah Pemain: ");
                    }

                    if (t.jumlahPemain < 1) {
                        cout << "Input habis, tim tidak ditambahkan." << endl;
                    } else {
                        insertLastTim(listTim, alokasiTim(t));
                        cout << "Tim " << t.namaTim << " berhasil ditambahkan." << endl;
                    }
                }
            }
        } else if (pilihan == 2) {
            // Cari tim berdasarkan id, lalu tampilkan datanya.
            string idTim;
            if (inputId("ID Tim yang dicari: ", idTim)) {
                adrTim p = findTim(listTim, idTim);
                if (p == NULL) {
                    cout << "Tim dengan ID " << idTim << " tidak ditemukan." << endl;
                } else {
                    cout << "ID: " << p->info.idTim << endl;
                    cout << "Nama: " << p->info.namaTim << endl;
                    cout << "Region: " << p->info.region << endl;
                    cout << "Jumlah Pemain: " << p->info.jumlahPemain << endl;
                }
            }
        } else if (pilihan == 3) {
            showTim(listTim);
        } else if (pilihan == 4) {
            // Daftarkan tim ke turnamen (insert relasi).
            string idTim;
            string idTurnamen;
            if (inputId("ID Tim: ", idTim) && inputId("ID Turnamen: ", idTurnamen)) {
                string tanggal = inputTeks("Tanggal Daftar (contoh 2026-12-06): ");

                InfoRelasi info;
                info.tanggalDaftar = tanggal;
                info.status = "Terdaftar";
                info.peringkat = 0;

                if (insertRelasi(listRelasi, listTim, listTurnamen, idTim, idTurnamen, info)) {
                    cout << "Berhasil: tim " << idTim
                         << " didaftarkan ke turnamen " << idTurnamen << "." << endl;
                }
            }
        } else if (pilihan == 5) {
            // Tambah turnamen baru di akhir list.
            Turnamen tr;
            string idTurnamen;
            if (inputId("ID Turnamen: ", idTurnamen)) {
                tr.idTurnamen = idTurnamen;
                if (findTurnamen(listTurnamen, tr.idTurnamen) != NULL) {
                    cout << "Gagal: ID turnamen sudah dipakai." << endl;
                } else {
                    tr.namaTurnamen = inputTeks("Nama Turnamen: ");
                    tr.format = inputTeks("Format: ");

                    // Prize pool berupa teks bebas. Ulangi kalau kosong.
                    tr.prizePool = inputTeks("Prize Pool (contoh: 2 Miliar): ");
                    while (tr.prizePool.empty() && !cin.eof()) {
                        cout << "Prize pool tidak boleh kosong." << endl;
                        tr.prizePool = inputTeks("Prize Pool (contoh: 2 Miliar): ");
                    }

                    // Mata uang juga teks bebas dan tidak boleh kosong.
                    tr.mataUang = inputTeks("Mata Uang (contoh: Rupiah): ");
                    while (tr.mataUang.empty() && !cin.eof()) {
                        cout << "Mata uang tidak boleh kosong." << endl;
                        tr.mataUang = inputTeks("Mata Uang (contoh: Rupiah): ");
                    }

                    // Kuota tim minimal 1 supaya turnamen bisa menerima tim.
                    tr.kuotaTim = inputAngka("Kuota Tim: ");
                    while (tr.kuotaTim < 1 && !cin.eof()) {
                        cout << "Kuota tim minimal 1." << endl;
                        tr.kuotaTim = inputAngka("Kuota Tim: ");
                    }

                    if (tr.prizePool.empty() || tr.mataUang.empty() ||
                        tr.kuotaTim < 1) {
                        cout << "Input habis, turnamen tidak ditambahkan." << endl;
                    } else {
                        insertLastTurnamen(listTurnamen, alokasiTurnamen(tr));
                        cout << "Turnamen " << tr.namaTurnamen << " berhasil ditambahkan." << endl;
                    }
                }
            }
        } else if (pilihan == 6) {
            // Cari turnamen berdasarkan id, lalu tampilkan datanya.
            string idTurnamen;
            if (inputId("ID Turnamen yang dicari: ", idTurnamen)) {
                adrTurnamen p = findTurnamen(listTurnamen, idTurnamen);
                if (p == NULL) {
                    cout << "Turnamen dengan ID " << idTurnamen << " tidak ditemukan." << endl;
                } else {
                    cout << "ID: " << p->info.idTurnamen << endl;
                    cout << "Nama: " << p->info.namaTurnamen << endl;
                    cout << "Format: " << p->info.format << endl;
                    cout << "Prize Pool: " << p->info.prizePool
                         << " " << p->info.mataUang << endl;
                    cout << "Kuota Tim: " << p->info.kuotaTim << endl;
                }
            }
        } else if (pilihan == 7) {
            showTurnamen(listTurnamen);
        } else if (pilihan == 8) {
            // Cek apakah tim dan turnamen tertentu sudah berelasi.
            string idTim;
            string idTurnamen;
            if (inputId("ID Tim: ", idTim) && inputId("ID Turnamen: ", idTurnamen)) {
                adrTim pTim = findTim(listTim, idTim);
                adrTurnamen pTurnamen = findTurnamen(listTurnamen, idTurnamen);

                if (pTim == NULL) {
                    cout << "Tim dengan ID " << idTim << " tidak ditemukan." << endl;
                } else if (pTurnamen == NULL) {
                    cout << "Turnamen dengan ID " << idTurnamen << " tidak ditemukan." << endl;
                } else {
                    adrRelasi pRelasi = findRelasi(listRelasi, idTim, idTurnamen);
                    if (pRelasi == NULL) {
                        cout << "Tim " << pTim->info.namaTim
                             << " BELUM terdaftar di turnamen "
                             << pTurnamen->info.namaTurnamen << "." << endl;
                    } else {
                        cout << "Relasi ditemukan:" << endl;
                        cout << "Tim: " << pRelasi->parent->info.namaTim << endl;
                        cout << "Turnamen: " << pRelasi->child->info.namaTurnamen << endl;
                        cout << "Tanggal Daftar: " << pRelasi->info.tanggalDaftar << endl;
                        cout << "Status: " << pRelasi->info.status << endl;
                        cout << "Peringkat: " << pRelasi->info.peringkat << endl;
                    }
                }
            }
        } else if (pilihan == 9) {
            // Fitur 9 (d): hapus tim beserta semua relasinya.
            string idTim;
            if (inputId("ID Tim yang dihapus: ", idTim)) {
                int jumlahRelasi = hapusTimBesertaRelasi(listTim, listRelasi, idTim);
                if (jumlahRelasi == -1) {
                    cout << "Tim dengan ID " << idTim << " tidak ditemukan." << endl;
                } else {
                    cout << "Tim dengan ID " << idTim << " berhasil dihapus. "
                         << jumlahRelasi << " relasi ikut terhapus." << endl;
                }
            }
        } else if (pilihan == 10) {
            // Fitur 10 (e): hapus turnamen beserta semua relasinya.
            string idTurnamen;
            if (inputId("ID Turnamen yang dihapus: ", idTurnamen)) {
                int jumlahRelasi = hapusTurnamenBesertaRelasi(listTurnamen, listRelasi, idTurnamen);
                if (jumlahRelasi == -1) {
                    cout << "Turnamen dengan ID " << idTurnamen << " tidak ditemukan." << endl;
                } else {
                    cout << "Turnamen dengan ID " << idTurnamen << " berhasil dihapus. "
                         << jumlahRelasi << " relasi ikut terhapus." << endl;
                }
            }
        } else if (pilihan == 11) {
            // Fitur 11 (f): hapus satu relasi, data tim/turnamen tetap ada.
            string idTim;
            string idTurnamen;
            if (inputId("ID Tim: ", idTim) && inputId("ID Turnamen: ", idTurnamen)) {
                if (deleteRelasi(listRelasi, idTim, idTurnamen)) {
                    cout << "Relasi tim " << idTim << " dan turnamen "
                         << idTurnamen << " berhasil dihapus." << endl;
                } else {
                    cout << "Relasi tim " << idTim << " dan turnamen "
                         << idTurnamen << " tidak ditemukan." << endl;
                }
            }
        } else if (pilihan == 12) {
            // Fitur 12 (l): tampilkan turnamen dari tim tertentu.
            string idTim;
            if (inputId("ID Tim: ", idTim)) {
                showTurnamenDariTim(listRelasi, listTim, idTim);
            }
        } else if (pilihan == 13) {
            // Fitur 13 (m): tampilkan tim dari turnamen tertentu.
            string idTurnamen;
            if (inputId("ID Turnamen: ", idTurnamen)) {
                showTimDariTurnamen(listRelasi, listTurnamen, idTurnamen);
            }
        } else if (pilihan == 14) {
            // Fitur 14 (p): hitung turnamen dari tim tertentu.
            string idTim;
            if (inputId("ID Tim: ", idTim)) {
                int jumlah = hitungTurnamenDariTim(listRelasi, listTim, idTim);
                if (jumlah == -1) {
                    cout << "Tim dengan ID " << idTim << " tidak ditemukan." << endl;
                } else {
                    cout << "Jumlah turnamen untuk tim " << idTim
                         << ": " << jumlah << endl;
                }
            }
        } else if (pilihan == 15) {
            // Fitur 15 (q): hitung tim di turnamen tertentu.
            string idTurnamen;
            if (inputId("ID Turnamen: ", idTurnamen)) {
                adrTurnamen p = findTurnamen(listTurnamen, idTurnamen);
                if (p == NULL) {
                    cout << "Turnamen dengan ID " << idTurnamen
                         << " tidak ditemukan." << endl;
                } else {
                    cout << "Jumlah tim di turnamen " << p->info.namaTurnamen
                         << ": " << hitungTimDiTurnamen(listRelasi, idTurnamen)
                         << endl;
                }
            }
        } else if (pilihan == 16) {
            // Fitur 16 (r): hitung dan tampilkan turnamen tanpa tim.
            showTurnamenTanpaTim(listRelasi, listTurnamen);
        } else if (pilihan == 17) {
            // Fitur 17 (n): semua tim beserta turnamen dan info relasinya.
            showSemuaTimDanTurnamen(listRelasi, listTim);
        } else if (pilihan == 18) {
            // Fitur 18 (o): semua turnamen beserta tim dan info relasinya.
            showSemuaTurnamenDanTim(listRelasi, listTurnamen);
        } else if (pilihan == 19) {
            // Fitur 19 (s): hitung dan tampilkan tim tanpa turnamen.
            showTimTanpaTurnamen(listRelasi, listTim);
        } else if (pilihan == 20) {
            // Fitur 20 (t): edit relasi lewat dua submenu.
            int submenu = inputAngka("Pilih submenu (1 = ganti turnamen dari tim, 2 = ganti tim dari turnamen): ");
            if (cin.eof()) {
                cout << "Input habis, operasi dibatalkan." << endl;
            } else if (submenu == 1) {
                // Submenu 1: ganti turnamen pada relasi tim.
                string idTim;
                string idTurnamenLama;
                string idTurnamenBaru;
                if (inputId("ID Tim: ", idTim) &&
                    inputId("ID Turnamen Lama: ", idTurnamenLama) &&
                    inputId("ID Turnamen Baru: ", idTurnamenBaru)) {
                    editRelasiGantiTurnamen(listRelasi, listTim, listTurnamen,
                                            idTim, idTurnamenLama, idTurnamenBaru);
                }
            } else if (submenu == 2) {
                // Submenu 2: ganti tim pada relasi turnamen.
                string idTurnamen;
                string idTimLama;
                string idTimBaru;
                if (inputId("ID Turnamen: ", idTurnamen) &&
                    inputId("ID Tim Lama: ", idTimLama) &&
                    inputId("ID Tim Baru: ", idTimBaru)) {
                    editRelasiGantiTim(listRelasi, listTim, listTurnamen,
                                       idTurnamen, idTimLama, idTimBaru);
                }
            } else {
                cout << "Pilihan submenu tidak ada." << endl;
            }
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak ada, silakan coba lagi." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
