#ifndef CIRCULARLIST_H
#define CIRCULARLIST_H

#include <string>

struct infotype {
    std::string nama, nim;
    char jenis_kelamin;
    float ipk;
};

struct ElmList {
    infotype info;
    ElmList* next;
};

using address = ElmList*;
struct List {
    address first;
};

void createList(List& L);
address alokasi(const infotype& x);
void dealokasi(address& P);
void insertFirst(List& L, address P);
void insertAfter(List& L, address Prec, address P);
void insertLast(List& L, address P);
void deleteFirst(List& L, address& P);
void deleteAfter(List& L, address Prec, address& P);
void deleteLast(List& L, address& P);
address findElm(const List& L, const infotype& x);
void printInfo(const List& L);

#endif
