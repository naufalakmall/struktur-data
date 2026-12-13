#include "circularlist.h"
#include <iostream>

void createList(List& L) {
    L.first = nullptr;
}

address alokasi(const infotype& x) {
    return new ElmList{x, nullptr};
}

void dealokasi(address& P) {
    delete P;
    P = nullptr;
}

// Dipanggil hanya untuk list yang sudah berisi elemen.
static address terakhir(const List& L) {
    address p = L.first;
    while (p->next != L.first) {
        p = p->next;
    }
    return p;
}

void insertFirst(List& L, address P) {
    if (!P) return;
    if (!L.first) {
        P->next = P;
    } else {
        address ekor = terakhir(L);
        P->next = L.first;
        ekor->next = P;
    }
    L.first = P;
}

// Prec adalah anggota L dan P adalah simpul baru.
void insertAfter(List& L, address Prec, address P) {
    if (!L.first || !Prec || !P) return;
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List& L, address P) {
    if (!L.first) {
        insertFirst(L, P);
    } else {
        insertAfter(L, terakhir(L), P);
    }
}

// Prec adalah anggota L. P menerima simpul yang dilepas.
void deleteAfter(List& L, address Prec, address& P) {
    P = nullptr;
    if (!L.first || !Prec) return;
    P = Prec->next;
    if (P == Prec) {
        L.first = nullptr;
    } else {
        Prec->next = P->next;
        if (P == L.first) L.first = Prec->next;
    }
    P->next = nullptr;
}

void deleteFirst(List& L, address& P) {
    P = nullptr;
    if (L.first) deleteAfter(L, terakhir(L), P);
}

void deleteLast(List& L, address& P) {
    P = nullptr;
    if (!L.first) return;
    address prec = L.first;
    while (prec->next->next != L.first) {
        prec = prec->next;
    }
    deleteAfter(L, prec, P);
}

address findElm(const List& L, const infotype& x) {
    if (!L.first) return nullptr;
    address p = L.first;
    do {
        if (p->info.nim == x.nim) return p;
        p = p->next;
    } while (p != L.first);
    return nullptr;
}

void printInfo(const List& L) {
    if (!L.first) return;
    address p = L.first;
    do {
        const infotype& x = p->info;
        std::cout << "Nama : " << x.nama << '\n'
                  << "NIM  : " << x.nim << '\n'
                  << "L/P  : " << x.jenis_kelamin << '\n'
                  << "IPK  : " << x.ipk << "\n\n";
        p = p->next;
    } while (p != L.first);
}
