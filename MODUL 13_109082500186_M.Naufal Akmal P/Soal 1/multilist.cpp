#include "multilist.h"
#include <iostream>
#include <new>

// Induk dan anak memakai aturan tautan dua arah yang sama.
template<class L, class Node>
static void sisip(L& data, Node p, Node kiri, Node kanan) {
    if (!p) return;
    p->prev = kiri;
    p->next = kanan;
    if (kiri) kiri->next = p;
    else data.first = p;
    if (kanan) kanan->prev = p;
    else data.last = p;
}

template<class L, class Node>
static void lepas(L& data, Node p) {
    if (!p) return;
    if (p->prev) p->prev->next = p->next;
    else data.first = p->next;
    if (p->next) p->next->prev = p->prev;
    else data.last = p->prev;
    p->prev = p->next = Nil;
}

static void hapusAnak(listanak& anak) {
    while (anak.first) {
        address_anak p;
        delFirstAnak(anak, p);
        dealokasiAnak(p);
    }
}

boolean ListEmpty(listinduk L) {
    return L.first == Nil;
}

void CreateList(listinduk& L) {
    L = {Nil, Nil};
}

address alokasi(infotypeinduk x) {
    return new (std::nothrow) elemen_list_induk{x, {Nil, Nil}, Nil, Nil};
}

void dealokasi(address p) {
    if (p) hapusAnak(p->lanak);
    delete p;
}

address findElm(listinduk L, infotypeinduk x) {
    for (address p = L.first; p; p = p->next) {
        if (p->info == x) return p;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address p) {
    for (address q = L.first; q; q = q->next) {
        if (q == p) return true;
    }
    return false;
}

address findBefore(listinduk L, address p) {
    if (!fFindElm(L, p)) return Nil;
    return p->prev;
}

void insertFirst(listinduk& L, address p) {
    sisip(L, p, address{}, L.first);
}

void insertLast(listinduk& L, address p) {
    sisip(L, p, L.last, address{});
}

void insertAfter(listinduk& L, address p, address prec) {
    if (prec) sisip(L, p, prec, prec->next);
}

void delFirst(listinduk& L, address& p) {
    p = L.first;
    lepas(L, p);
    if (p) hapusAnak(p->lanak);
}

void delLast(listinduk& L, address& p) {
    p = L.last;
    lepas(L, p);
    if (p) hapusAnak(p->lanak);
}

void delAfter(listinduk& L, address& p, address prec) {
    p = prec ? prec->next : Nil;
    lepas(L, p);
    if (p) hapusAnak(p->lanak);
}

void delP(listinduk& L, infotypeinduk x) {
    address p = findElm(L, x);
    lepas(L, p);
    dealokasi(p);
}

int nbList(listinduk L) {
    int jumlah = 0;
    for (address p = L.first; p; p = p->next) ++jumlah;
    return jumlah;
}

void printInfo(listinduk L) {
    for (address p = L.first; p; p = p->next) {
        std::cout << "Pegawai " << p->info << " | anak: ";
        printInfoAnak(p->lanak);
    }
}

boolean ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

void CreateListAnak(listanak& L) {
    L = {Nil, Nil};
}

address_anak alokasiAnak(infotypeanak x) {
    return new (std::nothrow) elemen_list_anak{x, Nil, Nil};
}

void dealokasiAnak(address_anak p) {
    delete p;
}

address_anak findElm(listanak L, infotypeanak x) {
    for (address_anak p = L.first; p; p = p->next) {
        if (p->info == x) return p;
    }
    return Nil;
}

boolean fFindElmanak(listanak L, address_anak p) {
    for (address_anak q = L.first; q; q = q->next) {
        if (q == p) return true;
    }
    return false;
}

address_anak findBeforeAnak(listanak L, infotypeinduk x, address_anak p) {
    if (!fFindElmanak(L, p) || p->info != x) return Nil;
    return p->prev;
}

void insertFirstAnak(listanak& L, address_anak p) {
    sisip(L, p, address_anak{}, L.first);
}

void insertLastAnak(listanak& L, address_anak p) {
    sisip(L, p, L.last, address_anak{});
}

void insertAfterAnak(listanak& L, address_anak p, address_anak prec) {
    if (prec) sisip(L, p, prec, prec->next);
}

void delFirstAnak(listanak& L, address_anak& p) {
    p = L.first;
    lepas(L, p);
}

void delLastAnak(listanak& L, address_anak& p) {
    p = L.last;
    lepas(L, p);
}

void delAfterAnak(listanak& L, address_anak& p, address_anak prec) {
    p = prec ? prec->next : Nil;
    lepas(L, p);
}

void delPAnak(listanak& L, infotypeanak x) {
    address_anak p = findElm(L, x);
    lepas(L, p);
    dealokasiAnak(p);
}

int nbListAnak(listanak L) {
    int jumlah = 0;
    for (address_anak p = L.first; p; p = p->next) ++jumlah;
    return jumlah;
}

void printInfoAnak(listanak L) {
    if (!L.first) std::cout << "(kosong)";
    for (address_anak p = L.first; p; p = p->next) {
        if (p != L.first) std::cout << ", ";
        std::cout << p->info;
    }
    std::cout << '\n';
}

void delAll(listinduk& L) {
    while (L.first) {
        address p;
        delFirst(L, p);
        dealokasi(p);
    }
}
