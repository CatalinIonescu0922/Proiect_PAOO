#include "elev.hpp"


// Default constructor keeps members in a valid, minimal state.
Elev::Elev() : nume(""), varsta(0), medie_intrare(0.0f) {}

Elev::Elev(const std::string& nume, int varsta, float medie_intrare)
    : nume(nume), varsta(varsta), medie_intrare(medie_intrare) {}


int Elev::getVarsta() const {
    return this->varsta;
}

float Elev::getMedie() const {
    return this->medie_intrare;
}

const std::string& Elev::getNume() const {
    return this->nume;
}
