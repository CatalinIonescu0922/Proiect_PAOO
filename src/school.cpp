#include "school.hpp"

#include <iostream>
#include <utility>

School::School(const std::string& nume, const std::string& adresa, std::size_t capacity)
    : numar_elevi(0),
      capacity(capacity ? capacity : 1),
      nume(nume),
      adresa(adresa),
      elevi(new Elev[this->capacity]) {
    std::cout << "Constructor: init scoala '" << this->nume << "' cu capacitate " << this->capacity << '\n';
}

// Deep copy constructor to prevent double-free and dangling pointers.
School::School(const School& other)
    : numar_elevi(other.numar_elevi),
      capacity(other.capacity),
      nume(other.nume),
      adresa(other.adresa),
      elevi(new Elev[capacity]) {
    for (std::size_t i = 0; i < numar_elevi; ++i) {
        elevi[i] = other.elevi[i];
    }
    std::cout << "Copy constructor: duplicare scoala '" << nume << "' cu " << numar_elevi << " elevi\n";
}

// Move constructor transfers ownership to avoid expensive copies.
School::School(School&& other) noexcept
    : numar_elevi(other.numar_elevi),
      capacity(other.capacity),
      nume(std::move(other.nume)),
      adresa(std::move(other.adresa)),
      elevi(other.elevi) {
    other.numar_elevi = 0;
    other.capacity = 0;
    other.elevi = nullptr;
    std::cout << "Move constructor: transfer proprietate scoala '" << nume << "'\n";
}

School::~School() {
    delete[] elevi;
    std::cout << "Destructor: eliberez elevii pentru scoala '" << nume << "'\n";
}

bool School::adaugareElev(const Elev& elev){
    if (numar_elevi >= capacity) {
        std::cout << "School reached maximum capacity (" << capacity << ")\n";
        return false;
    }

    elevi[numar_elevi] = elev;
    ++numar_elevi;
    return true;
}

void School::printareElevi() const {
    if (numar_elevi == 0) {
        std::cout << "Nu exista elevi inregistrati inca.\n";
        return;
    }

    for (std::size_t i = 0; i < this->numar_elevi; ++i) {
        std::cout << "Elev " << i + 1 << ": " << elevi[i].getNume()
                  << ", varsta " << elevi[i].getVarsta()
                  << ", media " << elevi[i].getMedie() << '\n';
    }
}

void School::printSchoala() const {
    std::cout << "Scoala " << this->getNume()
              << " situata la adresa " << this->getAdresa()
              << " (capacitate " << capacity << ", elevi inscrisi " << numar_elevi << ")\n";
}

const std::string& School::getNume() const {
    return nume;
}

const std::string& School::getAdresa() const {
    return adresa;
}

std::size_t School::getNumarElevi() const {
    return numar_elevi;
}

std::size_t School::getCapacity() const {
    return capacity;
}
