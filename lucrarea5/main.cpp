#include <iostream>
#include <memory>
#include <utility>
#include "Calculator.hpp"

int main() {
    std::cout << "=== 1. TESTARE OPERATII DE BAZA (ADUNARE, SCADERE, INMULTIRE, IMPARTIRE) ===\n";
    Calculator calc(10.0);
    calc.afiseazaStare("calc initial");

    calc.aduna(5.0);      // 10 + 5 = 15
    calc.scade(3.0);      // 15 - 3 = 12
    calc.inmulteste(4.0); // 12 * 4 = 48
    calc.imparte(6.0);    // 48 / 6 = 8
    calc.afiseazaStare("calc dupa cele 4 operatii");

    // Verificare protectie la impartirea cu zero
    calc.imparte(0.0);
    calc.afiseazaStare("calc dupa incercarea de impartire la 0");

    std::cout << "\n=== 2. TESTARE ITEM 10: RETURNAREA REFERINTEI LA *this ===\n";
    Calculator c1(1.0);
    Calculator c2(2.0);
    Calculator c3(100.0);

    c1 = c2 = c3;
    c1.afiseazaStare("c1 dupa c1 = c2 = c3");
    c2.afiseazaStare("c2 dupa c1 = c2 = c3");
    c3.afiseazaStare("c3 dupa c1 = c2 = c3");

    ((c1 += 20.0) -= 5.0) /= 5.0; // ((100 + 20) - 5) / 5 = 23
    c1.afiseazaStare("c1 dupa ((c1 += 20) -= 5) /= 5");

    c2.aduna(50.0).imparte(3.0).inmulteste(2.0); // ((100 + 50) / 3) * 2 = 100
    c2.afiseazaStare("c2 dupa apeluri inlantuite");

    std::cout << "\n=== 3. TESTARE ITEM 11: AUTO-ATRIBUIREA (SELF-ASSIGNMENT) ===\n";
    c1 = c1;
    c1.afiseazaStare("c1 dupa auto-atribuire directa (c1 = c1)");

    Calculator* ptrA = &c1;
    Calculator* ptrB = &c1;
    *ptrA = *ptrB;
    c1.afiseazaStare("c1 dupa auto-atribuire prin pointeri (*ptrA = *ptrB)");

    std::cout << "\n=== 4. TESTARE ITEM 12: COPIEREA TUTUROR PARTILOR UNUI OBIECT ===\n";
    CalculatorCuMemorie cm1(20.0, 0.0);
    cm1.aduna(30.0);         // rezultat devine 50, operatii = 1
    cm1.salveazaInMemorie(); // memorieSalvata devine 50
    cm1.imparte(2.0);        // rezultat devine 25, operatii = 2
    cm1.afiseazaStare("cm1 (original)");

    CalculatorCuMemorie cm2(cm1);
    cm2.afiseazaStare("cm2 (copiat prin Copy Constructor din cm1)");

    CalculatorCuMemorie cm3(999.0, 888.0);
    cm3.afiseazaStare("cm3 (inainte de atribuire)");

    cm3 = cm1;
    cm3.afiseazaStare("cm3 (dupa cm3 = cm1)");

    cm1.inmulteste(10.0);
    std::cout << "\nDupa modificarea lui cm1 (inmultire cu 10):\n";
    cm1.afiseazaStare("cm1");
    cm2.afiseazaStare("cm2 (ramane neschimbat)");
    cm3.afiseazaStare("cm3 (ramane neschimbat)");

    std::cout << "\n=== 5. TESTARE ITEM 13: GESTIONAREA RESURSELOR PRIN OBIECTE (RAII) ===\n";
    {
        // A. std::unique_ptr (un singur proprietar)
        // Predam imediat resursa returnata de createCalculator catre unique_ptr.
        std::unique_ptr<Calculator> pCalc1(createCalculator(50.0));
        pCalc1->aduna(25.0);
        pCalc1->afiseazaStare("pCalc1 (unique_ptr)");

        // Linia urmatoare ar genera eroare de compilare deoarece unique_ptr nu permite copierea:
        // std::unique_ptr<Calculator> pCalcCopie = pCalc1;

        // Putem doar sa transferam proprietatea folosind std::move:
        std::unique_ptr<Calculator> pCalc2 = std::move(pCalc1);
        std::cout << "Dupa std::move, pCalc1 este nullptr? " << (pCalc1 == nullptr ? "Da" : "Nu") << "\n";
        pCalc2->inmulteste(2.0);
        pCalc2->afiseazaStare("pCalc2 (dupa preluarea proprietatii)");

        // B. std::shared_ptr (proprietari multipli cu reference counting)
        std::shared_ptr<Calculator> sCalc1 = std::make_shared<Calculator>(10.0);
        std::cout << "Numar proprietari sCalc1 initial: " << sCalc1.use_count() << "\n";

        {
            std::shared_ptr<Calculator> sCalc2 = sCalc1; // Ambele detin acelasi Calculator
            std::cout << "Numar proprietari dupa copiere (sCalc2 = sCalc1): " << sCalc1.use_count() << "\n";
            sCalc2->aduna(90.0);
            sCalc1->afiseazaStare("sCalc1 (modificat prin sCalc2)");
        } // Aici iese din scop sCalc2, contorul scade la 1, dar obiectul NU este sters inca

        std::cout << "Numar proprietari dupa iesirea din bloc a lui sCalc2: " << sCalc1.use_count() << "\n";
    } // Aici ies din scop pCalc2 si sCalc1 -> memoria este eliberata automat, fara delete manual!
    std::cout << "Resursele gestionate de unique_ptr si shared_ptr au fost eliberate automat.\n";

    std::cout << "\n=== 6. TESTARE ITEM 14: COMPORTAMENTUL LA COPIERE IN CLASE RAII ===\n";
    CalculatorMutex mutexCalculator;

    // A. Strategia 1: Interzicerea copierii (CalculatorLock)
    std::cout << "-- Testare CalculatorLock (copiere interzisa) --\n";
    {
        CalculatorLock lock1(&mutexCalculator);
        std::cout << "In zona critica: mutex blocat = " << (mutexCalculator.esteBlocat ? "true" : "false") << "\n";
    } 
    std::cout << "Dupa iesirea din bloc: mutex blocat = " << (mutexCalculator.esteBlocat ? "true" : "false") << "\n";

    // B. Strategia 2: Reference-counting cu custom deleter (SharedCalculatorLock)
    std::cout << "\n-- Testare SharedCalculatorLock (reference-counting cu custom deleter) --\n";
    {
        SharedCalculatorLock sLock1(&mutexCalculator);
        std::cout << "Proprietari mutex (sLock1): " << sLock1.getNumarProprietari() << "\n";

        {
            SharedCalculatorLock sLock2(sLock1); // Copiere permisa: ambele impart acelasi mutex
            std::cout << "Proprietari mutex dupa copiere (sLock2): " << sLock1.getNumarProprietari() << "\n";
        } // sLock2 este distrus, dar mutex-ul RAMANE blocat pentru ca sLock1 inca il detine

        std::cout << "Dupa distrugerea lui sLock2, mutex inca blocat? "
                  << (mutexCalculator.esteBlocat ? "true" : "false") << "\n";
        std::cout << "Proprietari ramasi: " << sLock1.getNumarProprietari() << "\n";
    } // Abia acum, cand este distrus si ultimul proprietar (sLock1), se apeleaza automat unlock()!
    std::cout << "Dupa distrugerea lui sLock1, mutex blocat? "
              << (mutexCalculator.esteBlocat ? "true" : "false") << "\n";

    return 0;
}