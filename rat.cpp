//---------------------------------------------------------
// Fichier        : rat.h
// Auteur(s)      : Christopher Ristic
// Date           : 15.01.2024
// But            : Sous-Programme pour la classe Rat, manipulation de nombres rationnels avec des
//                  numérateurs et dénominateurs de taille arbitraire
// Modifications  :
// Compilateur    : Mingw-w64
//---------------------------------------------------------

#include "rat.h"
#include <iostream>
#include <stdexcept>
#include <numeric>  // Pour std::gcd


Rat::Rat(int64_t numerateur, int64_t denominateur) : num(numerateur), den(denominateur) {
    if (den == 0) {
        throw std::runtime_error("Denominateur ne peut pas etre zero");
    }
    simplifier();
}

void Rat::simplifier() {
    int64_t gcd = std::gcd(num, den);
    num /= gcd;
    den /= gcd;
    if (den < 0) { num = -num; den = -den; }
}

Rat Rat::operator+(const Rat& other) const {
    return Rat{num * other.den + other.num * den, den * other.den};
}
Rat Rat::operator-(const Rat& other) const {
    return Rat{num * other.den - other.num * den, den * other.den};
}
Rat Rat::operator*(const Rat& other) const {
    return Rat{num * other.num, den * other.den};
}
Rat Rat::operator/(const Rat& other) const {
    if (other.num == 0) {
        throw std::runtime_error("Division par zero");
    }
    return Rat{num * other.den, den * other.num};
}

Rat& Rat::operator+=(const Rat& other) {
    *this = *this + other;
    return *this;
}
Rat& Rat::operator-=(const Rat& other) {
    *this = *this - other;
    return *this;
}
Rat& Rat::operator*=(const Rat& other) {
    *this = *this * other;
    return *this;
}
Rat& Rat::operator/=(const Rat& other) {
    *this = *this / other;
    return *this;
}

bool Rat::operator==(const Rat& other) const {
    return num == other.num && den == other.den;
}
bool Rat::operator!=(const Rat& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& out, const Rat& r) {
    if (r.den == 1) {
        out << r.num;
    } else {
        out << r.num << "/" << r.den;
    }
    return out;
}
std::istream& operator>>(std::istream& in, Rat& r) {
    in >> std::ws;  // Ignorer les espaces blancs avant de lire le numérateur
    in >> r.num;

    char nextChar = in.peek();  // Utiliser peek() pour regarder le prochain caractère sans le consommer

    if (nextChar == '/') {
        in.get();  // Consommer le '/'
        if (!(in >> r.den)) {
            throw std::runtime_error("Erreur de lecture du dénominateur");
        }
    } else {
        r.den = 1;  // Si le prochain caractère n'est pas '/', définir le dénominateur à 1
    }

    r.simplifier();
    return in;
}


