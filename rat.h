//---------------------------------------------------------
// Fichier        : rat.h
// Auteur(s)      : Christopher Ristic
// Date           : 15.01.2024
// But            : Bibliothèque pour rat.cpp
// Modifications  :
// Compilateur    : Mingw-w64
//---------------------------------------------------------

#pragma once
#include <iostream>
#include <stdexcept>
#include <cstdint>

/**
 * @class Rat
 * @brief Classe pour la représentation et la manipulation de nombres rationnels.
 *
 * Cette classe permet de représenter des nombres rationnels avec des numérateurs
 * et dénominateurs de taille arbitraire. Elle fournit des fonctionnalités pour la lecture,
 * l'écriture, et des opérations arithmétiques courantes telles que l'addition,
 * la soustraction, la multiplication et la division.
 *
 * @note L'affichage des rationnels se fait de manière conventionnelle, avec une gestion spéciale
 *       des cas où le dénominateur vaut 1. De plus, la classe gère les formats de saisie variés pour
 *       les nombres rationnels et lance une exception en cas de dénominateur nul.
 *
 * Les opérateurs de comparaison et d'affichage sont également implémentés
 */

class Rat {
public:
    Rat() : num(0), den(1) {}
    explicit Rat(int64_t numerator, int64_t denominator);
    explicit Rat(int64_t numerateur) : Rat(numerateur, 1) {}

    Rat operator+(const Rat& other) const;
    Rat operator-(const Rat& other) const;
    Rat operator*(const Rat& other) const;
    Rat operator/(const Rat& other) const;

    Rat& operator+=(const Rat& other);
    Rat& operator-=(const Rat& other);
    Rat& operator*=(const Rat& other);
    Rat& operator/=(const Rat& other);
    bool operator==(const Rat& other) const;
    bool operator!=(const Rat& other) const;

    friend std::ostream& operator<<(std::ostream& flux, const Rat& r);
    friend std::istream& operator>>(std::istream& in, Rat& r);

private:
    int64_t num;
    int64_t den;

    void simplifier();
};

