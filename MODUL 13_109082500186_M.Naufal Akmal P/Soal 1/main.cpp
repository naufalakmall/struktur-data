#include "multilist.h"
#include <iostream>
#include <cassert>
#include <new>

int main() {
    listinduk pegawai;
    CreateList(pegawai);
    assert(ListEmpty(pegawai));

    // Masukkan simpul segera setelah alokasi berhasil.
    auto indukBaru = [](int id) {
        address p = alokasi(id);
        if (!p) throw std::bad_alloc();
        return p;
    };
    auto anakBaru = [](int id) {
        address_anak p = alokasiAnak(id);
        if (!p) throw std::bad_alloc();
        return p;
    };

    try {
        insertFirst(pegawai, indukBaru(101));
        insertLast(pegawai, indukBaru(103));
        address awal = findElm(pegawai, 101);
        insertAfter(pegawai, indukBaru(102), awal);
        address tengah = findElm(pegawai, 102);
        assert(fFindElm(pegawai, tengah));
        assert(findBefore(pegawai, tengah) == awal);

        listanak& anak = awal->lanak;
        CreateListAnak(anak);
        assert(ListEmptyAnak(anak));
        insertFirstAnak(anak, anakBaru(11));
        insertLastAnak(anak, anakBaru(13));
        insertAfterAnak(anak, anakBaru(12), anak.first);
        insertFirstAnak(tengah->lanak, anakBaru(21));
        address_anak kedua = findElm(anak, 12);
        assert(fFindElmanak(anak, kedua));
        assert(findBeforeAnak(anak, 12, kedua) == anak.first);

        std::cout << "Data awal (" << nbList(pegawai) << " pegawai)\n";
        printInfo(pegawai);
        std::cout << "Jumlah anak pegawai 101: " << nbListAnak(anak) << '\n';

        address_anak lepasAnak;
        delAfterAnak(anak, lepasAnak, anak.first);
        dealokasiAnak(lepasAnak);
        delLastAnak(anak, lepasAnak);
        dealokasiAnak(lepasAnak);
        delFirstAnak(anak, lepasAnak);
        dealokasiAnak(lepasAnak);
        assert(ListEmptyAnak(anak));
        insertLastAnak(anak, anakBaru(14));
        insertLastAnak(anak, anakBaru(15));
        delPAnak(anak, 14);
        std::cout << "Anak pegawai 101 setelah perubahan: ";
        printInfoAnak(anak);

        address lepasInduk;
        delAfter(pegawai, lepasInduk, awal);
        assert(ListEmptyAnak(lepasInduk->lanak));
        dealokasi(lepasInduk);
        std::cout << "Setelah pegawai 102 dihapus\n";
        printInfo(pegawai);
        delLast(pegawai, lepasInduk);
        dealokasi(lepasInduk);
        delFirst(pegawai, lepasInduk);
        dealokasi(lepasInduk);
        insertLast(pegawai, indukBaru(104));
        insertLast(pegawai, indukBaru(105));
        delP(pegawai, 104);
        delAll(pegawai);
        assert(ListEmpty(pegawai));
        std::cout << "Jumlah pegawai akhir: " << nbList(pegawai) << '\n';
    } catch (const std::bad_alloc&) {
        delAll(pegawai);
        std::cerr << "Alokasi memori gagal.\n";
        return 1;
    }
}
