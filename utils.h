#ifndef UTILS_H
#define UTILS_H

#include <string>
using namespace std;

int    inputInt(const string &prompt, int minVal, int maxVal);
string inputString(const string &prompt, size_t maxLen);
string inputKode(const string &prompt);
string inputTelp(const string &prompt);
bool   konfirmasi(const string &prompt);

string trim(const string &s);
string toUpper(string s);
string toLower(string s);
bool   containsIgnoreCase(const string &teks, const string &kunci);
string potong(const string &s, size_t lebar);

string tanggalSekarang();
int    tahunSekarang();

void printGaris(char c, int panjang);
void printJudul(const string &judul);
void pesanInfo(const string &pesan);
void pesanError(const string &pesan);
void pause();

#endif
