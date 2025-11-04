#pragma once 

#include <string>


class Elev {
    public:
        Elev(const std::string& nume, int varsta, float medie_intrare);
        Elev();
        ~Elev() = default;

        const std::string& getNume() const;
        int getVarsta() const;
        float getMedie() const;

    private:
        std::string nume;
        int varsta;
        float medie_intrare;
};
