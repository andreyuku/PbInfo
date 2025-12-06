#include <iostream>
#include <fstream>
using namespace std;

bool toateCifreleLaFel(int x) {
    int ultima = x % 10;
    while (x > 0) {
        if (x % 10 != ultima) return false;
        x /= 10;
    }
    return true;
}

// Întoarce numărul de factori primi și îi pune în p[], e[].
int descompunere(int x, int p[], int e[]) {
    int m = 0;
    int d = 2;
    while (x > 1 && d * d <= x) {
        int cnt = 0;
        while (x % d == 0) {
            x /= d;
            cnt++;
        }
        if (cnt > 0) {
            p[m] = d;
            e[m] = cnt;
            m++;
        }
        d++;
    }
    if (x > 1) {
        p[m] = x;
        e[m] = 1;
        m++;
    }
    return m;
}

int main() {
    ifstream fin("../pyk.in");
    ofstream fout("../pyk.out");

    int cerinta, k, n;
    fin >> cerinta >> k >> n;

    int v[1000];
    for (int i = 0; i < n; i++)
        fin >> v[i];

    if (cerinta == 1) {
        int filtrate[1000], m = 0;

        for (int i = 0; i < n; i++)
            if (toateCifreleLaFel(v[i]))
                filtrate[m++] = v[i];

        int mn = filtrate[0];
        int mx = filtrate[0];

        for (int i = 1; i < m; i++) {
            if (filtrate[i] < mn) mn = filtrate[i];
            if (filtrate[i] > mx) mx = filtrate[i];
        }

        fout << mn << " " << mx;
    }

    if (cerinta == 2) {
        long long P = 1;

        // produsul numerelor
        for (int i = 0; i < n; i++)
            P *= v[i];

        // factorizăm produsul P
        int pP[1000], eP[1000];
        int mP = descompunere(P, pP, eP);

        // determinăm y necesar
        int pY[1000], eY[1000];
        int mY = 0;

        for (int i = 0; i < mP; i++) {
            int rest = eP[i] % k;
            if (rest != 0) {
                pY[mY] = pP[i];
                eY[mY] = k - rest; // cât trebuie adăugat
                mY++;
            }
        }

        // afișare
        fout << mY << "\n";
        for (int i = 0; i < mY; i++)
            fout << pY[i] << " " << eY[i];
    }

    return 0;
}
