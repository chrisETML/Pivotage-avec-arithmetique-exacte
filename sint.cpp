//---------------------------------------------------------
// Fichier        : sint.cpp
// Auteur(s)      : Christopher Ristic
// Date           : 15.01.2024
// But            : Sous-Programme pour la classe Sint, manipulation d’entiers signés de taille arbitraire
// Modifications  :
// Compilateur    : Mingw-w64
//---------------------------------------------------------

#include <stdexcept>
#include "sint.h"
#include <string>

[[maybe_unused]] const Sint Sint::numZero = Sint(0);

Sint::Sint(int64_t value) : uint(static_cast<Uint>(std::abs(value))), isNegativ(value < 0) {
    normalize();
}

[[maybe_unused]] Sint::Sint(Uint  u, bool isNeg) : uint(std::move(u)), isNegativ(isNeg) {
    normalize();
}

Sint& Sint::operator+=(const Sint& last) {
    if (isNegativ == last.isNegativ) {
        uint = uint + last.uint;
    } else {
        if (uint >= last.uint) {
            uint -= last.uint;
        } else {
            uint = last.uint - uint;
            isNegativ = !isNegativ;
        }
    }
    normalize();
    return *this;
}

Sint& Sint::operator*=(const Sint& last) {
    uint *= last.uint;
    isNegativ = isNegativ != last.isNegativ;
    normalize();
    return *this;
}

Sint& Sint::operator-=(const Sint& last) {
    if (isNegativ == last.isNegativ) {
        if (uint >= last.uint) {
            uint = uint - last.uint;
        } else {
            uint = last.uint - uint;
            isNegativ = !isNegativ;
        }
    } else {
        uint += last.uint;
    }
    normalize();
    return *this;
}

Sint& Sint::operator/=(const Sint& last) {
    if (last.uint.isEqual(Uint(0))) {
        throw std::runtime_error("Division par zero");
    }
    uint = uint / last.uint;
    isNegativ = isNegativ != last.isNegativ;
    normalize();
    return *this;
}

std::ostream& operator<<(std::ostream& flux, const Sint& objet) {
    if (objet.isNegativ) {
        flux << static_cast<std::string>("-");
    }
    flux << objet.uint;
    return flux;
}

void Sint::normalize() {
    if (uint.isEqual(Uint(0))) {
        isNegativ = false;
    }
}

Sint operator*(const Sint &first, const Sint &last) {
    Sint result = first;
    result *= last;
    return result;
}

Sint operator+(const Sint &first, const Sint &last) {
    Sint result = first;
    result += last;
    return result;
}

Sint operator-(const Sint &first, const Sint &last) {
    Sint result = first;
    result -= last;
    return result;
}

Sint operator/(const Sint &first, const Sint &last) {
    Sint result = first;
    result /= last;
    return result;
}

std::strong_ordering Sint::operator<=>(const Sint& other) const {
    if (isNegativ == other.isNegativ) {
        return uint <=> other.uint;
    } else {
        return isNegativ ? std::strong_ordering::less : std::strong_ordering::greater;
    }
}

bool Sint::operator==(const Sint& other) const {
    return isNegativ == other.isNegativ && uint == other.uint;
}

bool Sint::operator!=(const Sint& other) const {
    return !(*this == other);
}
Sint Sint::operator-() const {
    return {uint, !isNegativ};
}
