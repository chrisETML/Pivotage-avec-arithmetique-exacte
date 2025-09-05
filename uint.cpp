//---------------------------------------------------------
// Fichier        : uint.cpp
// Auteur(s)      : Christopher Ristic
// Date           : 15.01.2024
// But            : Sous-Programme pour la classe Uint, représente un nombre entier non signé 64b
// Modifications  :
// Compilateur    : Mingw-w64
//---------------------------------------------------------

#include "uint.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>

Uint::Uint(uint64_t value) : base(baseDefaut) {
    if (value == 0) {
        myStr = "0";
    } else {
        while (value > 0) {
            int number = static_cast<int>(value % base);
            myStr = digitalToChar(number) + myStr;
            value /= base;
        }
    }
}

int Uint::charToDigital(char caracter) {
    if ('0' <= caracter && caracter <= '9') {
        return caracter - '0';
    } else if ('A' <= caracter && caracter <= 'Z') {
        return caracter - 'A' + 10;
    } else {
        throw std::invalid_argument("Conversion d’un caractere non numerique en nombre impossible.");
    }
}

void Uint::baseValidation() const {
    if (base < 2 || base > 36) {
        throw std::invalid_argument("Base d'affichage erronee.");
    }
}

void Uint::nonNegativeValidation() const {
    if (compare(Uint(0)) < 0) {
        throw std::invalid_argument("Impossible avec un nombre negatif.");
    }
}

[[maybe_unused]] void Uint::divisionValidation(const Uint &number) {
    if (number.isEqual(Uint(0))) {
        throw std::invalid_argument("Division par zero.");
    }
}

void Uint::removeZeros() {
    size_t pos = myStr.find_first_not_of('0');
    if (pos != std::string::npos) {
        myStr = myStr.substr(pos);
    } else {
        myStr = "0";
    }
}

char Uint::digitalToChar(int number) const {
    if (number < 0 || number >= base) {
        throw std::out_of_range("L'entree n'est pas un caractere.");
    }

    if (number < 10) {
        return static_cast<char>('0' + number);
    } else {
        return static_cast<char>('A' + (number - 10));
    }
}

int Uint::compare(const Uint &other) const {
    // Supprime les zeros de tete pour une comparaison précise
    std::string trimmedData = myStr;
    std::string trimmedOther = other.myStr;
    trimmedData.erase(0, trimmedData.find_first_not_of('0'));
    trimmedOther.erase(0, trimmedOther.find_first_not_of('0'));

    // Comparaison basée sur la longueur des chaînes
    if (trimmedData.length() < trimmedOther.length()) {
        return -1;
    } else if (trimmedData.length() > trimmedOther.length()) {
        return 1;
    }

    for (size_t i = 0; i < trimmedData.length(); ++i) {
        if (trimmedData[i] < trimmedOther[i]) {
            return -1;
        } else if (trimmedData[i] > trimmedOther[i]) {
            return 1;
        }
    }
    return 0;
}


std::string Uint::toString() const {
    return myStr;
}

std::ostream &operator<<(std::ostream &flux, const Uint &obj) {
    flux << obj.toString();
    return flux;
}

bool Uint::isEqual(const Uint &toCompare) const {
    return compare(toCompare) == 0;
}
std::pair<Uint,Uint> Uint::divide(const Uint &divisor) const {

    if (divisor.isEqual(Uint(0))) {
        throw std::runtime_error("Division by zero");
    }

    Uint quotient, reste;

    // Diviser chiffre par chiffre
    for (char digit : myStr) {
        reste = reste * Uint(baseDefaut) + Uint(charToDigital(digit));

        Uint tempQuotient(0);
        while (reste.compare(divisor) >= 0) {
            reste -= divisor;
            ++tempQuotient;
        }
        quotient = quotient * Uint(baseDefaut) + tempQuotient;
    }
    return std::make_pair(quotient, reste);
}


Uint& Uint::operator-=(const Uint& last) {
    // Vérification de la non-négativité et de la base.
    this->nonNegativeValidation();
    last.nonNegativeValidation();
    this->baseValidation();
    last.baseValidation();


    if (this->compare(last) < 0) {
        throw std::invalid_argument("La soustraction donnerait une valeur negative, Uint est un "
                                    "type non-signe.");
    }

    std::string result;
    int carry = 0;

    // Aligner les nombres en ajoutant des zéros au début du plus petit.
    std::string str1 = this->myStr;
    std::string str2 = last.myStr;
    std::reverse(str1.begin(), str1.end());
    std::reverse(str2.begin(), str2.end());

    while (str2.length() < str1.length()) {
        str2.push_back('0');
    }

    // Effectuer la soustraction chiffre par chiffre.
    for (size_t i = 0; i < str1.length(); ++i) {
        int digit1 = this->charToDigital(str1[i]);
        int digit2 = this->charToDigital(str2[i]) + carry;
        if (digit1 < digit2) {
            carry = 1;
            digit1 += base;
        } else {
            carry = 0;
        }
        result.push_back(this->digitalToChar(digit1 - digit2));
    }

    std::reverse(result.begin(), result.end());
    this->myStr = result;
    this->removeZeros();

    return *this;
}

Uint &Uint::operator*=(const Uint &last) {
    if (this->isEqual(Uint(0)) || last.isEqual(Uint(0))) {
        *this = Uint(0);
        return *this;
    }

    Uint result(0);
    Uint a = *this;
    Uint b = last;

    while (!b.isEqual(Uint(0))) {
        if (charToDigital(b.myStr.back()) % 2 == 1) {
            result += a;
        }
        a += a;

        int carry = 0;
        for (char & i : b.myStr) {
            int digit = charToDigital(i) + carry * 10;
            carry = digit % 2;
            i = digitalToChar(digit / 2);
        }
        b.removeZeros();
    }

    *this = result;
    return *this;
}

Uint& Uint::operator/=(const Uint& divisor) {
    if (divisor.isEqual(Uint(0))) {
        throw std::runtime_error("Division by zero");
    }

    // Si le dividende est plus petit que le diviseur, le résultat est 0
    if (this->compare(divisor) < 0) {
        *this = Uint(0);
        return *this;
    }

    Uint dividend = *this;
    Uint quotient(0);

    while (dividend.compare(divisor) >= 0) {
        dividend -= divisor;
        ++quotient;
    }
    *this = quotient;
    return *this;
}


Uint &Uint::operator+=(const Uint &last) {
    size_t maxLength = std::max(this->myStr.size(), last.myStr.size());
    int carry = 0;
    std::string result;

    std::string tempRhs = std::string(maxLength - last.myStr.size(), '0') + last.myStr;
    std::string tempThis = std::string(maxLength - this->myStr.size(), '0') + this->myStr;

    for (int i = static_cast<int>(maxLength) - 1; i >= 0; --i) {
        int tempSum = charToDigital(tempThis[i]) + charToDigital(tempRhs[i]) + carry;

        carry = tempSum / base;
        tempSum %= base;
        result.insert(0, 1, digitalToChar(tempSum));
    }

    if (carry > 0) {
        result.insert(0, 1, digitalToChar(carry));
    }

    this->myStr = result;
    removeZeros();
    return *this;
}

Uint operator*(Uint first, const Uint &last){
    return first *= last;
}

Uint operator+(const Uint &first, const Uint &last){
    Uint temp = first;
    temp += last;
    return temp;
}
Uint operator-(const Uint &first, const Uint &last){
    Uint temp = first;
    temp -= last;
    return temp;
}
Uint operator/(const Uint &first, const Uint &last){
    Uint temp = first;
    temp /= last;
    return temp;
}

std::strong_ordering Uint::operator<=>(const Uint& last) const {

    if (myStr.size() != last.myStr.size()) {
        return myStr.size() < last.myStr.size() ? std::strong_ordering::less : std::strong_ordering::greater;
    }

    // Si les chaines ont la meme longueur, compare caractère par caractère.
    for (size_t i = 0; i < myStr.size(); ++i) {
        if (myStr[i] != last.myStr[i]) {
            return myStr[i] < last.myStr[i] ? std::strong_ordering::less : std::strong_ordering::greater;
        }
    }

    // Si toutes les vérifications ci-dessus échouent, les nombres sont égaux.
    return std::strong_ordering::equal;
}

Uint Uint::operator%(const Uint& divisor) const {
    if (divisor.isEqual(Uint(0))) {
        throw std::runtime_error("Modulo par zero");
    }
    std::pair<Uint,Uint> divisionResult = this->divide(divisor);
    return divisionResult.second;
}

bool Uint::operator==(const Uint& last) const {
    return myStr == last.myStr;
}

bool Uint::operator!=(const Uint& other) const {
    return compare(other) != 0;
}


Uint& Uint::operator++() {
    *this += Uint(1);
    return *this;
}

Uint Uint::operator++(int) { // NOLINT(*-dcl21-cpp)
    Uint temp = *this;
    ++(*this);
    return temp;
}
