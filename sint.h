//---------------------------------------------------------
// Fichier        : sint.h
// Auteur(s)      : Christopher Ristic
// Date           : 15.01.2024
// But            : Bibliothèque pour sint.cpp
// Modifications  :
// Compilateur    : Mingw-w64
//---------------------------------------------------------

#pragma once
#include "uint.h"

/**
 * @class Sint
 * @brief Représente un entier signé de taille arbitraire.
 *
 * La classe Sint gère des entiers signés avec une précision arbitraire,
 * en s'appuyant sur la classe Uint pour la gestion de la partie entière non signée.
 * Elle fournit des opérateurs pour la manipulation arithmétique standard,
 * ainsi que pour les comparaisons.
 *
 * @note Utilise la normalisation pour maintenir une représentation cohérente,
 *       en particulier pour le signe et la valeur zéro.
 *
 */

class [[maybe_unused]] Sint {
public:
    Sint() : uint(), isNegativ(false) {}
    explicit Sint(int64_t value);
    [[maybe_unused]] Sint(Uint  u, bool isNeg);

    friend std::ostream& operator<<(std::ostream& flux, const Sint& objet);

    std::strong_ordering operator<=>(const Sint& other) const;
    Sint& operator/=(const Sint& last);
    Sint& operator*=(const Sint& last);
    Sint& operator-=(const Sint& last);
    Sint& operator+=(const Sint& last);
    bool  operator==(const Sint& other) const;
    bool  operator!=(const Sint& other) const;
    Sint  operator-() const;

private:
    Uint uint;
    bool isNegativ;
    [[maybe_unused]] static const Sint numZero;
    void normalize();
};

Sint operator*(const Sint &first, const Sint &last);
Sint operator+(const Sint &first, const Sint &last);
Sint operator-(const Sint &first, const Sint &last);
Sint operator/(const Sint &first, const Sint &last);