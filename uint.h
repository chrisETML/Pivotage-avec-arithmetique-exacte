//---------------------------------------------------------
// Fichier        : uint.h
// Auteur(s)      : Christopher Ristic
// Date           : 15.01.2024
// But            : Bibliothèque pour Uint.cpp
// Modifications  :
// Compilateur    : Mingw-w64
//---------------------------------------------------------


#pragma once

#include <cstdint>
#include <string>

/**
 * @class Uint
 * @brief Représente un grand nombre entier non signé.

 * @method
 * Pair divide(const Uint& divisor) const - Divise par un autre Uint, retourne quotient et reste.
 * int compare(const Uint& other)   const - Compare avec un autre Uint.
 * bool isEqual(const Uint& other)  const - Vérifie l'égalité avec un autre Uint.
 * std::string toString()           const - Convertit en chaîne de caractères.
 *
 * @private
 * std::string myStr - Nombre stocké en tant que chaîne.
 * int base - Base de la représentation numérique, par défaut 10.
 *
 * @private_method
 * void nonNegativeValidation() const - Vérifie la non-négativité.
 * void baseValidation()        const - Vérifie la validité de la base.
 * void removeZeros()                 - Enlève les zéros inutiles en tête.
 * char digitalToChar(int number)   const - Convertit un chiffre en caractère.
 * int charToDigital(char caracter) const - Convertit un caractère en chiffre.
 * void divisionValidation(const Uint& number) const - Valide les arguments de division.
 */

class Uint {
public:
    Uint(): base(baseDefaut) {}
    explicit Uint(uint64_t value);

    Uint& operator*=(const Uint& last);
    Uint& operator/=(const Uint& last);
    Uint& operator+=(const Uint& last);
    Uint& operator-=(const Uint& last);
    Uint& operator++();
    Uint  operator++(int); // NOLINT(*-dcl21-cpp)
    bool  operator==(const Uint& last)    const;
    bool  operator!=(const Uint& other)   const;
    Uint  operator% (const Uint& divisor) const;

    friend std::ostream& operator<<(std::ostream& flux, const Uint& objet);

    [[nodiscard]] std::pair<Uint,Uint> divide(const Uint& divisor) const;
    std::strong_ordering operator<=>(const Uint& last) const;
    [[nodiscard]] int  compare(const Uint& other)      const;
    [[nodiscard]] bool isEqual(const Uint& toCompare)  const;
    [[nodiscard]] std::string toString()               const;

private:
    static const int baseDefaut = 10;
    std::string myStr;
    int base;

    [[maybe_unused]] static void divisionValidation(const Uint& number);
    [[nodiscard]] char digitalToChar(int number) const;
    static int charToDigital(char caracter);
    void nonNegativeValidation() const;
    void baseValidation() const;
    void removeZeros();
};

Uint operator*(      Uint first,  const Uint &last);
Uint operator+(const Uint &first, const Uint &last);
Uint operator-(const Uint &first, const Uint &last);
Uint operator/(const Uint &first, const Uint &last);

