#include "elev.hpp"
#include "school.hpp"

#include <iostream>

// Helper that returns a School by value to illustrate move semantics.
School creareScoalaTemporara() {
    School scoala("Scoala Centrala", "Strada Lalelelor 12");
    scoala.adaugareElev(Elev("Ana Pop", 12, 9.50f));
    scoala.adaugareElev(Elev("Mihai Ionescu", 13, 9.10f));
    scoala.adaugareElev(Elev("Ioana Stan", 12, 9.75f));
    return scoala; // NRVO or move constructor if optimization is skipped
}

// Pass-by-value forces a copy so we can demonstrate why the deep copy is required.
void afiseazaCopieScoala(School scoala) {
    std::cout << "\n--- Copie de verificare ---\n";
    scoala.printSchoala();
    scoala.printareElevi();
}

int main() {
    std::cout << "--- Demo gestiune elevi ---\n";

    School scoalaOras("Scoala Gimnaziala Nr. 5", "Strada Principala 7", 5);
    scoalaOras.adaugareElev(Elev("Matei Georgescu", 11, 8.80f));
    scoalaOras.adaugareElev(Elev("Andreea Marin", 12, 9.30f));

    scoalaOras.printSchoala();
    scoalaOras.printareElevi();

    std::cout << "\n--- Construim din functie temporara (move constructor) ---\n";
    School scoalaTemporara = creareScoalaTemporara();
    scoalaTemporara.printSchoala();
    scoalaTemporara.printareElevi();

    std::cout << "\n--- Demonstram copie profunda ---\n";
    School scoalaCopiata(scoalaOras);  // Copy constructor
    scoalaCopiata.printSchoala();
    scoalaCopiata.printareElevi();

    afiseazaCopieScoala(scoalaOras); // Extra copy inside the helper

    std::cout << "\nLa finalul functiei main destructorul elibereaza memoria alocata dinamic.\n";
    return 0;
}
