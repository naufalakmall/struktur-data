#include "circularlist.h"
#include <iostream>

address createData(std::string nama, std::string nim,
                char jenis_kelamin, float ipk) {
    return alokasi({nama, nim, jenis_kelamin, ipk});
}

int main() {
    List L;
    createList(L);
    std::cout << "coba insert first, last, dan after\n";

    insertFirst(L, createData("Danu", "04", 'l', 4.0f));
    insertLast(L, createData("Fahmi", "06", 'l', 3.45f));
    insertFirst(L, createData("Bobi", "02", 'l', 3.71f));
    insertFirst(L, createData("Ali", "01", 'l', 3.3f));
    insertLast(L, createData("Gita", "07", 'p', 3.75f));

    infotype x{};
    x.nim = "07";
    address prec = findElm(L, x);
    insertAfter(L, prec, createData("Cindi", "03", 'p', 3.5f));

    x.nim = "02";
    prec = findElm(L, x);
    insertAfter(L, prec, createData("Hilmi", "08", 'p', 3.3f));

    x.nim = "04";
    prec = findElm(L, x);
    insertAfter(L, prec, createData("Eli", "05", 'p', 3.4f));
    printInfo(L);

    address lepas;
    while (L.first) {
        deleteFirst(L, lepas);
        dealokasi(lepas);
    }
    return 0;
}
