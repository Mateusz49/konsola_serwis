
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <fstream>

using namespace std;

class ZlecenieSerwisowe {
private:
    string numerZlecenia;
    string klient;
    string modelSprzetu;
    bool czyFirma;
    int priorytet;
    double kosztBazowy;

public:
    ZlecenieSerwisowe(string nowyNumerZlecenia, string nowyKlient,
                      string nowyModelSprzetu, bool nowyCzyFirma,
                      int nowyPriorytet, double nowyKosztBazowy)
    {
        numerZlecenia = nowyNumerZlecenia;
        klient = nowyKlient;
        modelSprzetu = nowyModelSprzetu;
        czyFirma = nowyCzyFirma;
        priorytet = nowyPriorytet;
        kosztBazowy = nowyKosztBazowy;
    }

    double obliczKosztKoncowy() const
    {
        double kosztKoncowy;

        if (priorytet == 1)
            kosztKoncowy = kosztBazowy * 1.0;
        else if (priorytet == 2)
            kosztKoncowy = kosztBazowy * 1.2;
        else
            kosztKoncowy = kosztBazowy * 1.5;

        if (czyFirma)
            kosztKoncowy = kosztKoncowy * 0.9;

        return kosztKoncowy;
    }

    void wyswietlInformacje() const
    {
        cout << fixed << setprecision(2);

        cout << "\nNumer zlecenia: " << numerZlecenia << endl;
        cout << "Klient: " << klient << endl;
        cout << "Model sprzetu: " << modelSprzetu << endl;

        cout << "Czy klient jest firma: ";

        if (czyFirma)
            cout << "Tak" << endl;
        else
            cout << "Nie" << endl;

        cout << "Priorytet zlecenia: " << priorytet << endl;
        cout << "Koszt bazowy: " << kosztBazowy << " zl" << endl;
        cout << "Koszt koncowy: " << obliczKosztKoncowy() << " zl" << endl;
    }

    string pobierzLinieDoRaportu() const
    {
        string linia = "Numer zlecenia: " + numerZlecenia +
            " | Klient: " + klient +
            " | Model sprzetu: " + modelSprzetu +
            " | Czy firma? " + string(czyFirma ? "Tak" : "Nie") +
            " | Priorytet: " + to_string(priorytet) +
            " | Koszt bazowy: " + to_string(kosztBazowy) +
            " | Koszt koncowy: " + to_string(obliczKosztKoncowy());

        return linia;
    }
};

class MenadzerSerwisu {
private:
    vector<ZlecenieSerwisowe> listaZlecen;
    int licznikZlecen;

public:

    MenadzerSerwisu()
    {
        licznikZlecen = 1;
    }

    void dodajZlecenie(string klient, string modelSprzetu, bool czyFirma, int priorytet, double kosztBazowy)
    {
        string numerZlecenia = "ZLEC/2026/";

        if (licznikZlecen < 10)
            numerZlecenia += "00";
        else if (licznikZlecen < 100)
            numerZlecenia += "0";

        numerZlecenia += to_string(licznikZlecen);

        ZlecenieSerwisowe noweZlecenie(numerZlecenia, klient, modelSprzetu, czyFirma, priorytet, kosztBazowy);

        listaZlecen.push_back(noweZlecenie);

        licznikZlecen++;

        cout << "\nDodano zlecenie!" << endl;
        cout << fixed << setprecision(2);
        cout << "Koszt koncowy po rabacie: " << noweZlecenie.obliczKosztKoncowy() << " zl" << endl;
    }

    void wyswietlWszystkie() const
    {
        if (listaZlecen.empty())
        {
            cout << "\nBrak zlecen w systemie!" << endl;
            return;
        }

        cout << "\n========== LISTA ZLECEN ==========" << endl;

        for (int i = 0; i < listaZlecen.size(); i++)
        {
            listaZlecen[i].wyswietlInformacje();
            cout << "----------------------------------" << endl;
        }
    }

    bool zapiszRaportDoPliku() const
    {
        ofstream plik("raport_konsola.txt");

        if (!plik.is_open())
        {
            cout << "\nBlad otwierania pliku!" << endl;
            return false;
        }

        plik << "========== RAPORT ZLECEN SERWISOWYCH ==========\n\n";

        if (listaZlecen.empty())
        {
            plik << "Brak zlecen w systemie.\n";
        }

        for (int i = 0; i < listaZlecen.size(); i++)
        {
            plik << listaZlecen[i].pobierzLinieDoRaportu() << endl;
        }

        plik.close();

        cout << "\nRaport zostal zapisany do pliku raport_konsola.txt" << endl;

        return true;
    }
};

int main()
{
    MenadzerSerwisu serwis;

    int wybor;

    do
    {
        cout << "\n==========================================" << endl;
        cout << "     SYSTEM OBSLUGI SERWISU IT (INF.04)" << endl;
        cout << "==========================================" << endl;

        cout << "1. Dodaj nowe zlecenie serwisowe" << endl;
        cout << "2. Wyswietl wszystkie przyjete zlecenia" << endl;
        cout << "3. Zapisz raport do pliku tekstowego" << endl;
        cout << "0. Zakoncz program" << endl;

        cout << "\nWybierz opcje: ";
        cin >> wybor;

        switch (wybor)
        {
            case 1:
            {
                string klient;
                string modelSprzetu;
                int czyFirma;
                int priorytet;
                double kosztBazowy = 0;

                cout << "\nPodaj nazwe klienta: ";
                getline(cin, klient);

                while (klient.empty())
                {
                    getline(cin, klient);
                }

                cout << "Podaj model sprzetu: ";
                getline(cin, modelSprzetu);

                while (modelSprzetu.empty())
                {
                    cout << "Model sprzetu nie moze byc pusty: ";
                    getline(cin, modelSprzetu);
                }

                do
                {
                    cout << "Czy klient jest firma? (1 - Tak, 0 - Nie): ";
                    cin >> czyFirma;

                    if (czyFirma != 0 && czyFirma != 1)
                        cout << "Blad! Wpisz 1 lub 0.\n";

                }while(czyFirma != 0 && czyFirma != 1);

                do
                {
                    cout << "Wybierz priorytet (1 - Standard, 2 - Pilny, 3 - Ekspres): ";
                    cin >> priorytet;

                    if (priorytet < 1 || priorytet > 3)
                        cout << "Blad! Wybierz priorytet od 1 do 3.\n";

                } while (priorytet < 1 || priorytet > 3);

                cout << "\nWybierz uslugi (wpisz numer, 0 aby zakonczyc):\n";

                cout << "[1] Czyszczenie ukladu chlodzenia - 80.00 zl\n";
                cout << "[2] Instalacja systemu - 120.00 zl\n";
                cout << "[3] Odzyskiwanie danych - 200.00 zl\n";
                cout << "[4] Diagnostyka podzespolow - 50.00 zl\n";

                int usluga;
                bool wybranoUsluge = false;

                do
                {
                    cout << "\nWybor: ";
                    cin >> usluga;

                    switch (usluga)
                    {
                        case 1:
                            kosztBazowy += 80;
                            wybranoUsluge = true;
                            cout << "Dodano czyszczenie chlodzenia.\n";
                            break;

                        case 2:
                            kosztBazowy += 120;
                            wybranoUsluge = true;
                            cout << "Dodano instalacje systemu.\n";
                            break;

                        case 3:
                            kosztBazowy += 200;
                            wybranoUsluge = true;
                            cout << "Dodano odzyskiwanie danych.\n";
                            break;

                        case 4:
                            kosztBazowy += 50;
                            wybranoUsluge = true;
                            cout << "Dodano diagnostyke.\n";
                            break;

                        case 0:
                            if (!wybranoUsluge)
                                cout << "Musisz wybrac przynajmniej jedna usluge!\n";
                            break;

                        default:
                            cout << "Nie ma takiej uslugi! Wybierz od 0 do 4.\n";
                    }

                } while (usluga != 0 || !wybranoUsluge);

                serwis.dodajZlecenie(
                    klient,
                    modelSprzetu,
                    czyFirma,
                    priorytet,
                    kosztBazowy
                );

                break;
            }

            case 2:
            {
                serwis.wyswietlWszystkie();
                break;
            }

            case 3:
            {
                serwis.zapiszRaportDoPliku();
                break;
            }

            case 0:
            {
                cout << "\nZamykanie programu..." << endl;
                break;
            }

            default:
            {
                cout << "\nNie ma takiej opcji! Wybierz ponownie." << endl;
            }
        }

    } while (wybor != 0);

    return 0;
}
