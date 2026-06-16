#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>
using namespace std;

const int MAX_KNYGU = 100;
const string FAILAS = "knygos.txt";

struct Knyga {
    int id;
    string pavadinimas;
    string autorius;
    int metai;
    int yraBibliotekoje; // 1 - yra, 0 - paimta
};

void nuskaitytiDuomenis(Knyga knygos[], int &kiekis);
void issaugotiDuomenis(Knyga knygos[], int kiekis);
void rodytiMeniu();
void rodytiVisasKnygas(Knyga knygos[], int kiekis);
void rodytiVienaKnyga(Knyga knygos[], int kiekis);
void pridetiKnyga(Knyga knygos[], int &kiekis);
void redaguotiKnyga(Knyga knygos[], int kiekis);
void istrintiKnyga(Knyga knygos[], int &kiekis);
void ieskotiKnygos(Knyga knygos[], int kiekis);
void rikiuotiPagalMetus(Knyga knygos[], int kiekis);
void statistika(Knyga knygos[], int kiekis);
int rastiPagalId(Knyga knygos[], int kiekis, int id);

int main() {
    Knyga knygos[MAX_KNYGU];
    int kiekis = 0;
    int pasirinkimas;

    nuskaitytiDuomenis(knygos, kiekis);

    do {
        rodytiMeniu();
        cout << "Pasirinkimas: ";
        cin >> pasirinkimas;

        switch (pasirinkimas) {
            case 1:
                rodytiVisasKnygas(knygos, kiekis);
                break;
            case 2:
                rodytiVienaKnyga(knygos, kiekis);
                break;
            case 3:
                pridetiKnyga(knygos, kiekis);
                issaugotiDuomenis(knygos, kiekis);
                break;
            case 4:
                redaguotiKnyga(knygos, kiekis);
                issaugotiDuomenis(knygos, kiekis);
                break;
            case 5:
                istrintiKnyga(knygos, kiekis);
                issaugotiDuomenis(knygos, kiekis);
                break;
            case 6:
                ieskotiKnygos(knygos, kiekis);
                break;
            case 7:
                rikiuotiPagalMetus(knygos, kiekis);
                issaugotiDuomenis(knygos, kiekis);
                break;
            case 8:
                statistika(knygos, kiekis);
                break;
            case 0:
                issaugotiDuomenis(knygos, kiekis);
                cout << "Programa baigta. Duomenys issaugoti faile knygos.txt" << endl;
                break;
            default:
                cout << "Tokio pasirinkimo nera." << endl;
        }
    } while (pasirinkimas != 0);

    return 0;
}

void nuskaitytiDuomenis(Knyga knygos[], int &kiekis) {
    ifstream fin(FAILAS.c_str());
    string id, pavadinimas, autorius, metai, yra;

    kiekis = 0;

    if (!fin) {
        cout << "Failas knygos.txt nerastas." << endl;
        return;
    }

    while (getline(fin, id, ';') && kiekis < MAX_KNYGU) {
        getline(fin, pavadinimas, ';');
        getline(fin, autorius, ';');
        getline(fin, metai, ';');
        getline(fin, yra);

        knygos[kiekis].id = atoi(id.c_str());
        knygos[kiekis].pavadinimas = pavadinimas;
        knygos[kiekis].autorius = autorius;
        knygos[kiekis].metai = atoi(metai.c_str());
        knygos[kiekis].yraBibliotekoje = atoi(yra.c_str());
        kiekis++;
    }

    fin.close();
}

void issaugotiDuomenis(Knyga knygos[], int kiekis) {
    ofstream fout(FAILAS.c_str());

    for (int i = 0; i < kiekis; i++) {
        fout << knygos[i].id << ";"
             << knygos[i].pavadinimas << ";"
             << knygos[i].autorius << ";"
             << knygos[i].metai << ";"
             << knygos[i].yraBibliotekoje << endl;
    }

    fout.close();
}

void rodytiMeniu() {
    cout << "\n===== BIBLIOTEKOS KNYGU APSKAITA =====" << endl;
    cout << "1. Rodyti visas knygas" << endl;
    cout << "2. Rodyti viena knyga pagal ID" << endl;
    cout << "3. Prideti nauja knyga" << endl;
    cout << "4. Redaguoti knyga" << endl;
    cout << "5. Istrinti knyga" << endl;
    cout << "6. Ieskoti knygos pagal pavadinima arba autoriu" << endl;
    cout << "7. Rikiuoti knygas pagal metus" << endl;
    cout << "8. Rodyti statistika" << endl;
    cout << "0. Baigti darba" << endl;
}

void rodytiVisasKnygas(Knyga knygos[], int kiekis) {
    cout << "\n";
    cout << left << setw(5) << "ID"
         << setw(30) << "Pavadinimas"
         << setw(25) << "Autorius"
         << setw(8) << "Metai"
         << "Busena" << endl;
    cout << "--------------------------------------------------------------------------" << endl;

    for (int i = 0; i < kiekis; i++) {
        cout << left << setw(5) << knygos[i].id
             << setw(30) << knygos[i].pavadinimas
             << setw(25) << knygos[i].autorius
             << setw(8) << knygos[i].metai;

        if (knygos[i].yraBibliotekoje == 1) {
            cout << "Yra" << endl;
        } else {
            cout << "Paimta" << endl;
        }
    }
}

void rodytiVienaKnyga(Knyga knygos[], int kiekis) {
    int id;
    cout << "Iveskite knygos ID: ";
    cin >> id;

    int vieta = rastiPagalId(knygos, kiekis, id);

    if (vieta == -1) {
        cout << "Knyga nerasta." << endl;
    } else {
        cout << "ID: " << knygos[vieta].id << endl;
        cout << "Pavadinimas: " << knygos[vieta].pavadinimas << endl;
        cout << "Autorius: " << knygos[vieta].autorius << endl;
        cout << "Metai: " << knygos[vieta].metai << endl;
        cout << "Busena: ";
        if (knygos[vieta].yraBibliotekoje == 1) cout << "Yra" << endl;
        else cout << "Paimta" << endl;
    }
}

void pridetiKnyga(Knyga knygos[], int &kiekis) {
    if (kiekis >= MAX_KNYGU) {
        cout << "Masyvas pilnas, naujos knygos prideti negalima." << endl;
        return;
    }

    Knyga nauja;

    cout << "Iveskite ID: ";
    cin >> nauja.id;

    if (rastiPagalId(knygos, kiekis, nauja.id) != -1) {
        cout << "Toks ID jau yra." << endl;
        return;
    }

    cin.ignore();
    cout << "Iveskite pavadinima: ";
    getline(cin, nauja.pavadinimas);

    cout << "Iveskite autoriu: ";
    getline(cin, nauja.autorius);

    cout << "Iveskite metus: ";
    cin >> nauja.metai;

    cout << "Ar knyga yra bibliotekoje? 1 - taip, 0 - ne: ";
    cin >> nauja.yraBibliotekoje;

    knygos[kiekis] = nauja;
    kiekis++;

    cout << "Knyga prideta." << endl;
}

void redaguotiKnyga(Knyga knygos[], int kiekis) {
    int id;
    cout << "Iveskite redaguojamos knygos ID: ";
    cin >> id;

    int vieta = rastiPagalId(knygos, kiekis, id);

    if (vieta == -1) {
        cout << "Knyga nerasta." << endl;
        return;
    }

    cin.ignore();
    cout << "Naujas pavadinimas: ";
    getline(cin, knygos[vieta].pavadinimas);

    cout << "Naujas autorius: ";
    getline(cin, knygos[vieta].autorius);

    cout << "Nauji metai: ";
    cin >> knygos[vieta].metai;

    cout << "Busena 1 - yra, 0 - paimta: ";
    cin >> knygos[vieta].yraBibliotekoje;

    cout << "Knyga atnaujinta." << endl;
}

void istrintiKnyga(Knyga knygos[], int &kiekis) {
    int id;
    cout << "Iveskite trinamos knygos ID: ";
    cin >> id;

    int vieta = rastiPagalId(knygos, kiekis, id);

    if (vieta == -1) {
        cout << "Knyga nerasta." << endl;
        return;
    }

    for (int i = vieta; i < kiekis - 1; i++) {
        knygos[i] = knygos[i + 1];
    }

    kiekis--;
    cout << "Knyga istrinta." << endl;
}

void ieskotiKnygos(Knyga knygos[], int kiekis) {
    string tekstas;
    bool rasta = false;

    cin.ignore();
    cout << "Iveskite paieskos teksta: ";
    getline(cin, tekstas);

    for (int i = 0; i < kiekis; i++) {
        if (knygos[i].pavadinimas.find(tekstas) != string::npos ||
            knygos[i].autorius.find(tekstas) != string::npos) {
            cout << knygos[i].id << " - " << knygos[i].pavadinimas
                 << " - " << knygos[i].autorius << endl;
            rasta = true;
        }
    }

    if (!rasta) {
        cout << "Pagal ivesta teksta knygu nerasta." << endl;
    }
}

void rikiuotiPagalMetus(Knyga knygos[], int kiekis) {
    for (int i = 0; i < kiekis - 1; i++) {
        for (int j = i + 1; j < kiekis; j++) {
            if (knygos[i].metai > knygos[j].metai) {
                Knyga laikina = knygos[i];
                knygos[i] = knygos[j];
                knygos[j] = laikina;
            }
        }
    }

    cout << "Knygos surikiuotos pagal metus." << endl;
}

void statistika(Knyga knygos[], int kiekis) {
    int yra = 0;
    int paimta = 0;

    for (int i = 0; i < kiekis; i++) {
        if (knygos[i].yraBibliotekoje == 1) {
            yra++;
        } else {
            paimta++;
        }
    }

    cout << "\nKnygu kiekis: " << kiekis << endl;
    cout << "Yra bibliotekoje: " << yra << endl;
    cout << "Paimta: " << paimta << endl;
}

int rastiPagalId(Knyga knygos[], int kiekis, int id) {
    for (int i = 0; i < kiekis; i++) {
        if (knygos[i].id == id) {
            return i;
        }
    }

    return -1;
}
