#include "utils.h"

#include <iostream>
#include <cctype>
#include <cstdlib>
#include <ctime>

static void bacaBaris(string &line) {
    if (!getline(cin, line)) {
        cout << "\n\nInput berakhir (EOF). Program dihentikan.\n";
        exit(0);
    }
    if (!line.empty() && line[line.size() - 1] == '\r') {
        line.erase(line.size() - 1);
    }
}

string trim(const string &s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

string toUpper(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)toupper((unsigned char)s[i]);
    return s;
}

string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

bool containsIgnoreCase(const string &teks, const string &kunci) {
    return toLower(teks).find(toLower(kunci)) != string::npos;
}

string potong(const string &s, size_t lebar) {
    if (s.size() <= lebar) return s;
    if (lebar <= 3) return s.substr(0, lebar);
    return s.substr(0, lebar - 3) + "...";
}

int inputInt(const string &prompt, int minVal, int maxVal) {
    string line;
    while (true) {
        cout << prompt;
        bacaBaris(line);
        line = trim(line);

        if (line.empty()) {
            pesanError("Input tidak boleh kosong.");
            continue;
        }

        bool valid = true;
        for (size_t i = 0; i < line.size(); i++) {
            bool tandaMinus = (i == 0 && line[i] == '-' && line.size() > 1);
            if (!isdigit((unsigned char)line[i]) && !tandaMinus) {
                valid = false;
                break;
            }
        }
        if (!valid) {
            pesanError("Input harus berupa angka bulat.");
            continue;
        }
        if (line.size() > 9) {
            pesanError("Angka terlalu besar.");
            continue;
        }

        int nilai = atoi(line.c_str());
        if (nilai < minVal || nilai > maxVal) {
            cout << "  [!] Input harus di antara " << minVal << " sampai " << maxVal << ".\n";
            continue;
        }
        return nilai;
    }
}

string inputString(const string &prompt, size_t maxLen) {
    string line;
    while (true) {
        cout << prompt;
        bacaBaris(line);
        line = trim(line);
        if (line.empty()) {
            pesanError("Input tidak boleh kosong.");
        } else if (line.size() > maxLen) {
            cout << "  [!] Input maksimal " << maxLen << " karakter.\n";
        } else {
            return line;
        }
    }
}

string inputKode(const string &prompt) {
    string line;
    while (true) {
        cout << prompt;
        bacaBaris(line);
        line = toUpper(trim(line));

        bool valid = line.size() >= 2 && line.size() <= 10;
        for (size_t i = 0; i < line.size() && valid; i++) {
            if (!isalnum((unsigned char)line[i])) valid = false;
        }
        if (valid) return line;
        pesanError("Kode/ID harus 2-10 karakter alfanumerik tanpa spasi (contoh: B001).");
    }
}

string inputTelp(const string &prompt) {
    string line;
    while (true) {
        cout << prompt;
        bacaBaris(line);
        line = trim(line);

        bool valid = line.size() >= 8 && line.size() <= 15;
        for (size_t i = 0; i < line.size() && valid; i++) {
            if (!isdigit((unsigned char)line[i])) valid = false;
        }
        if (valid) return line;
        pesanError("Nomor telepon harus berisi 8-15 digit angka.");
    }
}

bool konfirmasi(const string &prompt) {
    string line;
    while (true) {
        cout << prompt << " (y/n): ";
        bacaBaris(line);
        line = toLower(trim(line));
        if (line == "y" || line == "ya") return true;
        if (line == "n" || line == "tidak") return false;
        pesanError("Masukkan 'y' atau 'n'.");
    }
}

string tanggalSekarang() {
    time_t now = time(NULL);
    tm *lt = localtime(&now);
    char buf[32];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M", lt);
    return string(buf);
}

int tahunSekarang() {
    time_t now = time(NULL);
    tm *lt = localtime(&now);
    return lt->tm_year + 1900;
}

void printGaris(char c, int panjang) {
    cout << string(panjang, c) << "\n";
}

void printJudul(const string &judul) {
    cout << "\n";
    printGaris('=', 60);
    int pad = (60 - (int)judul.size()) / 2;
    if (pad < 0) pad = 0;
    cout << string(pad, ' ') << judul << "\n";
    printGaris('=', 60);
}

void pesanInfo(const string &pesan) {
    cout << "  [i] " << pesan << "\n";
}

void pesanError(const string &pesan) {
    cout << "  [!] " << pesan << "\n";
}

void pause() {
    cout << "\nTekan ENTER untuk melanjutkan...";
    string dummy;
    bacaBaris(dummy);
}
