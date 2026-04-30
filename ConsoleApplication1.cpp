#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <string>


using namespace std;

int main()
{
    double k1, k2;
    double L1, L2;
    double T1, T2;
    int n1, n2;

    string wczytany, wypluty;
    string nazwa, jednostka;

    cout << "Podaj nazwe pliku wejsciowego:\n";
    cin >> wczytany;

    ifstream plik;
    plik.open(wczytany, ios::in);

    plik >> nazwa >> L1 >> jednostka;
    plik >> nazwa >> L2 >> jednostka;
    plik >> nazwa >> k1 >> jednostka;
    plik >> nazwa >> k2 >> jednostka;
    plik >> nazwa >> T1 >> jednostka;
    plik >> nazwa >> T2 >> jednostka;
    plik >> nazwa >> n1;
    plik >> nazwa >> n2;

    plik.close();

    double q = (T1 - T2) / (L1 / k1 + L2 / k2);
    double Tint = T1 - q * L1 / k1;

    vector<double> x;
    vector<double> T;

    double dx1 = L1 / n1;
    double dx2 = L2 / n2;

    for (int i = 0; i <= n1; i++)
    {
        double xi = i * dx1;
        double Ti = T1 - q * xi / k1;

        x.push_back(xi);
        T.push_back(Ti);
    }

    for (int i = 1; i <= n2; i++)
    {
        double xi = L1 + i * dx2;
        double Ti = Tint - q * (xi - L1) / k2;

        x.push_back(xi);
        T.push_back(Ti);
    }


    cout << "Podaj nazwe pliku wyjsciowego:\n";
    cin >> wypluty;


    ofstream plik2(wypluty);

    plik2 << setw(20) << "x [m]" << setw(20) << "T [K]" << endl;

    plik2 << scientific << setprecision(6);

    for (size_t i = 0; i  < x.size(); i++)
    {
        plik2 << setw(20) << x[i]
            << setw(20) << T[i] << endl;
    }

    plik2.close();

    return 0;
}