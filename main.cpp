#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Darbuotojas {
    int id;
    string vardas;
    string pareigos;
    int menesioValandos;
    int maxValandos;
    bool laisvas;
};

void nuskaitytiFaila(vector<Darbuotojas>& darbuotojai) {
    ifstream failas("darbuotojai.txt");

    if (!failas) {
        cout << "Nepavyko atidaryti darbuotojai.txt failo.\n";
        return;
    }

    string eilute;

    while (getline(failas, eilute)) {
        stringstream ss(eilute);
        Darbuotojas d;
        string laikinas;
        string laisvas;

        getline(ss, laikinas, ';');
        d.id = stoi(laikinas);

        getline(ss, d.vardas, ';');
        getline(ss, d.pareigos, ';');

        getline(ss, laikinas, ';');
        d.menesioValandos = stoi(laikinas);

        getline(ss, laikinas, ';');
        d.maxValandos = stoi(laikinas);

        getline(ss, laisvas, ';');
        d.laisvas = (laisvas == "1");

        darbuotojai.push_back(d);
    }

    failas.close();
}

void issaugotiFaila(const vector<Darbuotojas>& darbuotojai) {
    ofstream failas("darbuotojai.txt");

    for (const auto& d : darbuotojai) {
        failas << d.id << ";"
               << d.vardas << ";"
               << d.pareigos << ";"
               << d.menesioValandos << ";"
               << d.maxValandos << ";"
               << d.laisvas << endl;
    }

    failas.close();
    cout << "Duomenys issaugoti.\n";
}

void rodytiDarbuotojus(const vector<Darbuotojas>& darbuotojai) {
    cout << left << setw(5) << "ID"
         << setw(15) << "Vardas"
         << setw(25) << "Pareigos"
         << setw(18) << "Menesio val."
         << setw(12) << "Limitas"
         << setw(10) << "Laisvas" << endl;

    cout << string(85, '-') << endl;

    for (const auto& d : darbuotojai) {
        cout << left << setw(5) << d.id
             << setw(15) << d.vardas
             << setw(25) << d.pareigos
             << setw(18) << d.menesioValandos
             << setw(12) << d.maxValandos
             << setw(10) << (d.laisvas ? "Taip" : "Ne") << endl;
    }
}

void pridetiDarbuotoja(vector<Darbuotojas>& darbuotojai) {
    Darbuotojas d;

    cout << "ID: ";
    cin >> d.id;
    cin.ignore();

    cout << "Vardas: ";
    getline(cin, d.vardas);

    cout << "Pareigos Operatorius/Operatore/Vadovo pavaduotojas: ";
    getline(cin, d.pareigos);

    cout << "Menesio dirbtos valandos: ";
    cin >> d.menesioValandos;

    cout << "Maksimalus valandu limitas: ";
    cin >> d.maxValandos;

    cout << "Ar darbuotojas laisvas? 1 - taip, 0 - ne: ";
    cin >> d.laisvas;

    darbuotojai.push_back(d);

    cout << "Darbuotojas pridetas.\n";
}

void ieskotiPagalVarda(const vector<Darbuotojas>& darbuotojai) {
    string vardas;
    bool rasta = false;

    cin.ignore();
    cout << "Iveskite darbuotojo varda: ";
    getline(cin, vardas);

    for (const auto& d : darbuotojai) {
        if (d.vardas == vardas) {
            cout << d.id << " " << d.vardas
                 << " | " << d.pareigos
                 << " | Valandos: " << d.menesioValandos
                 << "/" << d.maxValandos
                 << " | Laisvas: " << (d.laisvas ? "Taip" : "Ne") << endl;

            rasta = true;
        }
    }

    if (!rasta) {
        cout << "Tokio darbuotojo sarase nera.\n";
    }
}

void redaguotiDarbuotoja(vector<Darbuotojas>& darbuotojai) {
    int id;
    cout << "Iveskite darbuotojo ID: ";
    cin >> id;

    for (auto& d : darbuotojai) {
        if (d.id == id) {
            cout << "Naujos menesio valandos: ";
            cin >> d.menesioValandos;

            cout << "Naujas maksimalus limitas: ";
            cin >> d.maxValandos;

            cout << "Ar darbuotojas laisvas? 1 - taip, 0 - ne: ";
            cin >> d.laisvas;

            cout << "Duomenys atnaujinti.\n";
            return;
        }
    }

    cout << "Darbuotojas nerastas.\n";
}

void salintiDarbuotoja(vector<Darbuotojas>& darbuotojai) {
    int id;
    cout << "Iveskite darbuotojo ID: ";
    cin >> id;

    for (int i = 0; i < darbuotojai.size(); i++) {
        if (darbuotojai[i].id == id) {
            darbuotojai.erase(darbuotojai.begin() + i);
            cout << "Darbuotojas pasalintas.\n";
            return;
        }
    }

    cout << "Darbuotojas nerastas.\n";
}

void ieskotiKandidatu(const vector<Darbuotojas>& darbuotojai) {
    int pamainosTipas;
    int pasirinkimas;
    int pamainosValandos;
    string pamaina;
    string reikalingosPareigos;
    bool rasta = false;

    cout << "Kokiai pamainai reikia darbuotojo?\n";
    cout << "1. Rytine\n";
    cout << "2. Vakarine\n";
    cout << "3. Naktine\n";
    cout << "Pasirinkimas: ";
    cin >> pamainosTipas;

    if (pamainosTipas == 1) {
        pamaina = "Rytine";
    } else if (pamainosTipas == 2) {
        pamaina = "Vakarine";
    } else if (pamainosTipas == 3) {
        pamaina = "Naktine";
    } else {
        cout << "Neteisingas pamainos pasirinkimas.\n";
        return;
    }

    cout << "Kokio darbuotojo reikia?\n";
    cout << "1. Operatorius / Operatore\n";
    cout << "2. Vadovo pavaduotojas\n";
    cout << "Pasirinkimas: ";
    cin >> pasirinkimas;

    if (pasirinkimas == 1) {
        reikalingosPareigos = "operatorius";
    } else if (pasirinkimas == 2) {
        reikalingosPareigos = "vadovo pavaduotojas";
    } else {
        cout << "Neteisingas darbuotojo tipo pasirinkimas.\n";
        return;
    }

    if (pamaina == "Naktine" && reikalingosPareigos == "vadovo pavaduotojas") {
        cout << "Vadovo pavaduotojai negali dirbti naktiniu pamainu.\n";
        return;
    }

    cout << "Kiek valandu truks pamaina? ";
    cin >> pamainosValandos;

    cout << "\nGalimi kandidatai:\n";

    for (const auto& d : darbuotojai) {
        bool tinkaPareigos = false;

        if (reikalingosPareigos == "operatorius") {
            if (d.pareigos == "Operatorius" || d.pareigos == "Operatore") {
                tinkaPareigos = true;
            }
        }

        if (reikalingosPareigos == "vadovo pavaduotojas") {
            if (d.pareigos == "Vadovo pavaduotojas") {
                tinkaPareigos = true;
            }
        }

        if (tinkaPareigos &&
            d.laisvas &&
            d.menesioValandos + pamainosValandos <= d.maxValandos) {

            cout << d.id << ". " << d.vardas
                 << " | " << d.pareigos
                 << " | Pamaina: " << pamaina
                 << " | Dabar: " << d.menesioValandos
                 << "/" << d.maxValandos
                 << " | Po pamainos: "
                 << d.menesioValandos + pamainosValandos
                 << "/" << d.maxValandos << endl;

            rasta = true;
        }
    }

    if (!rasta) {
        cout << "Galimu kandidatu nerasta.\n";
    }
}

void rikiuotiPagalValandas(vector<Darbuotojas>& darbuotojai) {
    sort(darbuotojai.begin(), darbuotojai.end(),
         [](const Darbuotojas& a, const Darbuotojas& b) {
             return a.menesioValandos < b.menesioValandos;
         });

    cout << "Darbuotojai surikiuoti pagal menesio valandas.\n";
}

void rikiuotiPagalID(vector<Darbuotojas>& darbuotojai) {
    sort(darbuotojai.begin(), darbuotojai.end(),
         [](const Darbuotojas& a, const Darbuotojas& b) {
             return a.id < b.id;
         });

    cout << "Darbuotojai surikiuoti pagal ID.\n";
}

void rodytiStatistika(const vector<Darbuotojas>& darbuotojai) {
    int laisvi = 0;
    int suma = 0;

    for (const auto& d : darbuotojai) {
        if (d.laisvas) {
            laisvi++;
        }

        suma += d.menesioValandos;
    }

    double vidurkis = 0;

    if (!darbuotojai.empty()) {
        vidurkis = (double)suma / darbuotojai.size();
    }

    cout << "Darbuotoju skaicius: " << darbuotojai.size() << endl;
    cout << "Laisvu darbuotoju: " << laisvi << endl;
    cout << "Uzimtu darbuotoju: " << darbuotojai.size() - laisvi << endl;
    cout << fixed << setprecision(2);
    cout << "Vidutinis menesio valandu skaicius: " << vidurkis << endl;
}

int main() {
    vector<Darbuotojas> darbuotojai;
    int pasirinkimas;

    nuskaitytiFaila(darbuotojai);

    do {
        cout << "\n===== TRUKSTAMU DARBUOTOJU PAIESKOS SISTEMA =====\n";
        cout << "1. Rodyti visus darbuotojus\n";
        cout << "2. Ieskoti darbuotojo pagal varda\n";
        cout << "3. Prideti darbuotoja\n";
        cout << "4. Redaguoti darbuotoja\n";
        cout << "5. Pasalinti darbuotoja\n";
        cout << "6. Ieskoti galimu kandidatu\n";
        cout << "7. Rikiuoti pagal menesio valandas\n";
        cout << "8. Rikiuoti pagal ID\n";
        cout << "9. Rodyti statistika\n";
        cout << "10. Issaugoti duomenis i faila\n";
        cout << "0. Baigti programa\n";
        cout << "Pasirinkimas: ";
        cin >> pasirinkimas;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Klaida! Reikia ivesti skaiciu.\n";
            continue;
        }

        switch (pasirinkimas) {
            case 1:
                rodytiDarbuotojus(darbuotojai);
                break;
            case 2:
                ieskotiPagalVarda(darbuotojai);
                break;
            case 3:
                pridetiDarbuotoja(darbuotojai);
                break;
            case 4:
                redaguotiDarbuotoja(darbuotojai);
                break;
            case 5:
                salintiDarbuotoja(darbuotojai);
                break;
            case 6:
                ieskotiKandidatu(darbuotojai);
                break;
            case 7:
                rikiuotiPagalValandas(darbuotojai);
                break;
            case 8:
                rikiuotiPagalID(darbuotojai);
                break;
            case 9:
                rodytiStatistika(darbuotojai);
                break;
            case 10:
                issaugotiFaila(darbuotojai);
                break;
            case 0:
                issaugotiFaila(darbuotojai);
                cout << "Programa baigta.\n";
                break;
            default:
                cout << "Neteisingas pasirinkimas.\n";
        }

    } while (pasirinkimas != 0);

    return 0;
}