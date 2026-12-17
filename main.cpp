#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

string boshJoyniTozala(const string& satr) {
    size_t bosh = 0;
    while (bosh < satr.size() && isspace(static_cast<unsigned char>(satr[bosh]))) {
        ++bosh;
    }
    size_t oxir = satr.size();
    while (oxir > bosh && isspace(static_cast<unsigned char>(satr[oxir - 1]))) {
        --oxir;
    }
    return satr.substr(bosh, oxir - bosh);
}

int katakRaqaminiOl(const string& kirish) {
    string s = boshJoyniTozala(kirish);
    if (s.empty()) {
        throw runtime_error("Son kiriting!");
    }

    size_t i = 0;
    bool manfiy = false;
    if (s[i] == '+' || s[i] == '-') {
        manfiy = (s[i] == '-');
        ++i;
    }
    if (i == s.size()) {
        throw runtime_error("Son kiriting!");
    }

    for (size_t j = i; j < s.size(); ++j) {
        if (!isdigit(static_cast<unsigned char>(s[j]))) {
            throw runtime_error("Son kiriting!");
        }
    }

    int son = 0;
    try {
        son = stoi(s);
    } catch (...) {
        throw runtime_error("Son kiriting!");
    }

    if (manfiy && son > 0) {
        son = -son;
    }

    if (son < 1 || son > 9) {
        throw runtime_error("Son 1 dan 9 gacha bo'lishi kerak!");
    }

    return son;
}

void chiz(const char taxta[9]) {
    for (int q = 0; q < 3; ++q) {
        for (int u = 0; u < 3; ++u) {
            int indeks = q * 3 + u;
            cout << " " << taxta[indeks];
            if (u < 2) {
                cout << " |";
            }
        }
        cout << "\n";
        if (q < 2) {
            cout << "---+---+---\n";
        }
    }
}

char golib(const char taxta[9]) {
    const int yutuqlar[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };

    for (int i = 0; i < 8; ++i) {
        int a = yutuqlar[i][0];
        int b = yutuqlar[i][1];
        int c = yutuqlar[i][2];

        if (taxta[a] == taxta[b] && taxta[b] == taxta[c]) {
            if (taxta[a] == 'X') {
                return 'X';
            } else if (taxta[a] == 'O') {
                return 'O';
            }
        }
    }

    return ' ';
}

bool durangmi(const char taxta[9]) {
    for (int i = 0; i < 9; ++i) {
        if (taxta[i] != 'X' && taxta[i] != 'O') {
            return false;
        }
    }
    return golib(taxta) == ' ';
}

void yurish(char taxta[9], int katak, char oyinchi) {
    if (katak < 1 || katak > 9) {
        throw runtime_error("Son 1 dan 9 gacha bo'lishi kerak!");
    }

    int indeks = katak - 1;
    if (taxta[indeks] == 'X' || taxta[indeks] == 'O') {
        throw runtime_error("Bu katak band!");
    }

    taxta[indeks] = oyinchi;
}

int main() {
    char taxta[9];
    for (int i = 0; i < 9; ++i) {
        taxta[i] = static_cast<char>('1' + i);
    }

    char joriyOyinchi = 'X';
    char yakuniyGolib = ' ';

    while (true) {
        chiz(taxta);
        cout << "O'yinchi " << joriyOyinchi << ", katakni tanlang (1-9): ";

        string satr;
        if (!getline(cin, satr)) {
            return 0;
        }

        try {
            int katak = katakRaqaminiOl(satr);
            yurish(taxta, katak, joriyOyinchi);

            yakuniyGolib = golib(taxta);
            if (yakuniyGolib == 'X' || yakuniyGolib == 'O') {
                break;
            } else if (durangmi(taxta)) {
                break;
            } else {
                if (joriyOyinchi == 'X') {
                    joriyOyinchi = 'O';
                } else {
                    joriyOyinchi = 'X';
                }
            }
        } catch (const exception& xato) {
            cout << "Xato: " << xato.what() << "\n";
        }
    }

    chiz(taxta);

    if (yakuniyGolib == 'X') {
        cout << "G'olib: X o'yinchi! Tabriklaymiz!\n";
    } else if (yakuniyGolib == 'O') {
        cout << "G'olib: O o'yinchi! Tabriklaymiz!\n";
    } else {
        cout << "Durang!\n";
    }

    return 0;
}
