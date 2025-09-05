//---------------------------------------------------------
// Fichier        : main.cpp
// Auteur(s)      : Christopher Ristic
// Date           : 15.01.2024
// But            : Pivotage avec arithmétique exacte
// Modifications  :
// Compilateur    : Mingw-w64
//---------------------------------------------------------

#include <iostream>
#include "rat.h"
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;
using Ligne   = vector<Rat>;
using Matrice = vector<Ligne>;

void printMatrice(const Matrice& matrice);
void pivot(Matrice& matrice, size_t linePivot, size_t columnPivot);


int main(int argc, char* argv[]) {
    string cheminFichier = "C:/Users/ChrisPC/Desktop/cour/Nouveau dossier/cmake-build-debug/Nouveau document texte.txt";  // Remplacez par le chemin réel du fichier


    ifstream fichier(cheminFichier);
    if (!fichier) {
        cerr << "Erreur lors de l'ouverture du fichier." << endl;
        return EXIT_FAILURE;
    }

    int m, n;
    fichier >> m >> n;
    Matrice systeme(m, Ligne(n));

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (!(fichier >> systeme[i][j])) {
                cerr << "Erreur de lecture du coefficient à la ligne " << i << ", colonne " << j << endl;
                return EXIT_FAILURE;
            }
        }
    }

    fichier.close();

    printMatrice(systeme);
    for (size_t i = 0; i < systeme.size(); ++i) {
        pivot(systeme, i, i);
        printMatrice(systeme);
    }

}


void printMatrice(const Matrice& matrice) {
    for (const Ligne& ligne : matrice) {
        for (const Rat& elem : ligne) {
            cout << setw(10)
                 << elem
                 << " ";
        }
        cout << endl;
    }
    cout << "---------------------------------" << endl;
}

void pivot(Matrice& matrice, size_t linePivot, size_t columnPivot) {
    Rat elementPivot = matrice[linePivot][columnPivot];

    if (elementPivot == Rat(0)) {
        cerr << "Pivotage sur un pivot nul impossible." << endl;
        return; // Sort de la fonction si le pivot est zéro pour éviter une division par zéro
    }

    size_t nbLignes = matrice.size();
    size_t nbColonnes = matrice[0].size();

    // Diviser toute la ligne de pivot par l'élément de pivot
    Rat pivot = matrice[linePivot][columnPivot];
    for (size_t j = 0; j < nbColonnes; ++j) {
        matrice[linePivot][j] /= pivot;
    }

    // Rendre zéro tous les autres éléments de la colonne de pivot
    for (size_t i = 0; i < nbLignes; ++i) {
        if (i != linePivot) {
            Rat facteur = matrice[i][columnPivot];
            for (size_t j = 0; j < nbColonnes; ++j) {
                matrice[i][j] -= facteur * matrice[linePivot][j];
            }
        }
    }
}
