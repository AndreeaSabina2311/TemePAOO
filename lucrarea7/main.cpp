#include <iostream>
#include <vector>
#include <memory>
#include <utility>
#include "Forme.hpp"


using Geometrie::Cerc;
using Geometrie::Dreptunghi;

int main() {
    std::cout << "=== 1. TESTARE NAMESPACES SI POLIMORFISM (INTERFETE + FUNCTII VIRTUALE) ===\n";
    // Creare obiecte din namespace-ul Geometrie
    Cerc cerc1("Cerc Mic", 3.0);
    Dreptunghi dreptunghi1("Dreptunghi Principal", 4.0, 5.0);

    // Folosirea unui vector de pointeri catre clasa de baza Forma (polimorfism)
    std::vector<Geometrie::Forma*> forme;
    forme.push_back(&cerc1);
    forme.push_back(&dreptunghi1);

    std::cout << "Apel polimorfic al functiei virtuale afiseaza():\n";
    for (const Geometrie::Forma* f : forme) {
        f->afiseaza();
    }

    std::cout << "\nApel prin interfata pura IForma:\n";
    Geometrie::afiseazaRaportInterfata(cerc1);
    Geometrie::afiseazaRaportInterfata(dreptunghi1);

    std::cout << "\n=== 2. TESTARE COPY ASSIGNMENT OPERATOR (operator=) ===\n";
    Cerc cerc2("Cerc Temporar", 10.0);
    std::cout << "Inainte de copiere:\n";
    cerc1.afiseaza();
    cerc2.afiseaza();

    // Apelam Copy Assignment Operator: cerc2 primeste o copie independenta a lui cerc1
    cerc2 = cerc1;
    std::cout << "Dupa cerc2 = cerc1 (Copy Assignment):\n";
    cerc1.afiseaza();
    cerc2.afiseaza();

    std::cout << "\n=== 3. TESTARE MOVE ASSIGNMENT OPERATOR (operator= cu std::move) ===\n";
    Dreptunghi dreptunghi2("Dreptunghi Destinatie", 1.0, 1.0);
    std::cout << "Inainte de mutare:\n";
    dreptunghi1.afiseaza();
    dreptunghi2.afiseaza();

    // Apelam Move Assignment Operator: dreptunghi2 preia memoria lui dreptunghi1,
    // iar dreptunghi1 ramane gol (eticheta = nullptr, dimensiuni = 0).
    dreptunghi2 = std::move(dreptunghi1);
    std::cout << "Dupa dreptunghi2 = std::move(dreptunghi1) (Move Assignment):\n";
    dreptunghi1.afiseaza();
    dreptunghi2.afiseaza();

    std::cout << "\n=== 4. TESTARE ALTI OPERATORI SUPRAINCARCATI (operator<< si operator==) ===\n";
    // Testare operator<<
    std::cout << "Afisare directa cu operator<<: " << cerc2 << "\n";
    std::cout << "Afisare directa cu operator<<: " << dreptunghi2 << "\n";

    // Testare operator== (compara ariile a doua forme)
    Dreptunghi dreptunghi3("Alt Dreptunghi", 2.0, 10.0); // Arie = 20, la fel ca dreptunghi2 (4 * 5)
    std::cout << "dreptunghi2 == dreptunghi3 (au aceeasi arie)? "
              << (dreptunghi2 == dreptunghi3 ? "Da" : "Nu") << "\n";
    std::cout << "cerc2 == dreptunghi2 (au aceeasi arie)? "
              << (cerc2 == dreptunghi2 ? "Da" : "Nu") << "\n";

    return 0;
}