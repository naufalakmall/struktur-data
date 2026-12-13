#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

using boolean = bool;
constexpr auto Nil = nullptr;
using infotypeanak = int;
using infotypeinduk = int;
using address = struct elemen_list_induk*;
using address_anak = struct elemen_list_anak*;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next, prev;
};

struct listanak {
    address_anak first, last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next, prev;
};

struct listinduk {
    address first, last;
};
using list = listinduk;

boolean ListEmpty(listinduk L);
void CreateList(listinduk& L);
address alokasi(infotypeinduk x);
void dealokasi(address p);
address findElm(listinduk L, infotypeinduk x);
boolean fFindElm(listinduk L, address p);
address findBefore(listinduk L, address p);
void insertFirst(listinduk& L, address p);
void insertLast(listinduk& L, address p);
void insertAfter(listinduk& L, address p, address prec);
void delFirst(listinduk& L, address& p);
void delLast(listinduk& L, address& p);
void delAfter(listinduk& L, address& p, address prec);
void delP(listinduk& L, infotypeinduk x);
int nbList(listinduk L);
void printInfo(listinduk L);

boolean ListEmptyAnak(listanak L);
void CreateListAnak(listanak& L);
address_anak alokasiAnak(infotypeanak x);
void dealokasiAnak(address_anak p);
address_anak findElm(listanak L, infotypeanak x);
boolean fFindElmanak(listanak L, address_anak p);
address_anak findBeforeAnak(listanak L, infotypeinduk x, address_anak p);
void insertFirstAnak(listanak& L, address_anak p);
void insertLastAnak(listanak& L, address_anak p);
void insertAfterAnak(listanak& L, address_anak p, address_anak prec);
void delFirstAnak(listanak& L, address_anak& p);
void delLastAnak(listanak& L, address_anak& p);
void delAfterAnak(listanak& L, address_anak& p, address_anak prec);
void delPAnak(listanak& L, infotypeanak x);
int nbListAnak(listanak L);
void printInfoAnak(listanak L);

void delAll(listinduk& L);

#endif
