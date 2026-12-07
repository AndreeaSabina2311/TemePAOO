#ifndef FORME_HPP
#define FORME_HPP

#include <iostream>
#include <string>
#include <utility> // necesar pentru std::move

namespace Geometrie {

    //nested namespace pentru constante matematice
    namespace Constante {
        const double PI = 3.1415926535;
    }

    //interfata (clasa abstracta pura) pentru forme geometrice
    class IForma {
    public:
        virtual ~IForma() = default;

        virtual double calculeazaArie() const = 0;
        virtual double calculeazaPerimetru() const = 0;
    };

    class Forma : public IForma {
    protected:
        // folosit pentru a ilustra gestionarea memoriei in operatorii de atribuire (copy si move).
        std::string* eticheta;

    public:
        // Constructor implicit 
        explicit Forma(const std::string& nume = "Forma generica")
            : eticheta(new std::string(nume)) {
        }

        // Destructor virtual
        ~Forma() override {
            delete eticheta;
        }

        // COPY CONSTRUCTOR (Deep Copy)
        Forma(const Forma& rhs)
            : eticheta(rhs.eticheta != nullptr ? new std::string(*rhs.eticheta) : nullptr) {
        }

        // MOVE CONSTRUCTOR
        Forma(Forma&& rhs) noexcept
            : eticheta(rhs.eticheta) {
            rhs.eticheta = nullptr;
        }

        // CERINTA 1: COPY ASSIGNMENT OPERATOR
        // Returneaza referinta la *this si trateaza corect auto-atribuirea.
        Forma& operator=(const Forma& rhs) {
            if (this == &rhs) {
                return *this;
            }

            std::string* vecheaEticheta = eticheta;
            eticheta = (rhs.eticheta != nullptr) ? new std::string(*rhs.eticheta) : nullptr;
            delete vecheaEticheta;

            return *this;
        }

        // Elibereaza vechea resursa, preia resursa din rhs si seteaza rhs pe nullptr pentru a evita eliberarea dubla a memoriei.
        Forma& operator=(Forma&& rhs) noexcept {
            if (this != &rhs) {
                delete eticheta;
                eticheta = rhs.eticheta;
                rhs.eticheta = nullptr;
            }
            return *this;
        }

        // Compara doua forme geometrice dupa aria lor.
        bool operator==(const Forma& rhs) const {
            return this->calculeazaArie() == rhs.calculeazaArie();
        }

        // Getter sigur pentru eticheta (trateaza si cazul in care obiectul a fost mutat)
        std::string getEticheta() const {
            if (eticheta == nullptr) {
                return "[Obiect mutat / gol]";
            }
            return *eticheta;
        }

        // CERINTA 2: FUNCTIE VIRTUALA 
        virtual void afiseaza() const {
            std::cout << "Forma: " << getEticheta()
                      << " | Arie: " << calculeazaArie()
                      << " | Perimetru: " << calculeazaPerimetru() << "\n";
        }
    };

    // CERINTA 1: SUPRAINCARCAREA OPERATORULUI DE AFISARE (operator<<)
    inline std::ostream& operator<<(std::ostream& os, const Forma& forma) {
        os << "[" << forma.getEticheta()
           << " -> Arie: " << forma.calculeazaArie()
           << ", Perimetru: " << forma.calculeazaPerimetru() << "]";
        return os;
    }

    // CERINTA 2: SUBCLASA 1 - Cerc (mosteneste Forma)
    class Cerc : public Forma {
    private:
        double raza;

    public:
        explicit Cerc(const std::string& nume = "Cerc", double r = 1.0)
            : Forma(nume), raza(r) {
        }

        // Copy constructor
        Cerc(const Cerc& rhs)
            : Forma(rhs), raza(rhs.raza) {
        }

        // Move constructor
        Cerc(Cerc&& rhs) noexcept
            : Forma(std::move(rhs)), raza(rhs.raza) {
            rhs.raza = 0.0;
        }

        // Copy assignment operator
        Cerc& operator=(const Cerc& rhs) {
            if (this != &rhs) {
                Forma::operator=(rhs); // Copiem partea clasei de baza
                raza = rhs.raza;       // Copiem membrul propriu
            }
            return *this;
        }

        // Move assignment operator
        Cerc& operator=(Cerc&& rhs) noexcept {
            if (this != &rhs) {
                Forma::operator=(std::move(rhs)); // Mutam partea clasei de baza
                raza = rhs.raza;                  // Mutam membrul propriu
                rhs.raza = 0.0;
            }
            return *this;
        }

        // Implementarea functiilor pur virtuale din IForma
        double calculeazaArie() const override {
            return Constante::PI * raza * raza;
        }

        double calculeazaPerimetru() const override {
            return 2.0 * Constante::PI * raza;
        }

        // Suprascrierea functiei virtuale din Forma
        void afiseaza() const override {
            std::cout << "[Cerc] " << getEticheta()
                      << " | Raza: " << raza
                      << " | Arie: " << calculeazaArie()
                      << " | Perimetru: " << calculeazaPerimetru() << "\n";
        }
    };

    // CERINTA 2: SUBCLASA 2 - Dreptunghi (mosteneste Forma)
    class Dreptunghi : public Forma {
    private:
        double lungime;
        double latime;

    public:
        explicit Dreptunghi(const std::string& nume = "Dreptunghi", double L = 1.0, double l = 1.0)
            : Forma(nume), lungime(L), latime(l) {
        }

        // Copy constructor
        Dreptunghi(const Dreptunghi& rhs)
            : Forma(rhs), lungime(rhs.lungime), latime(rhs.latime) {
        }

        // Move constructor
        Dreptunghi(Dreptunghi&& rhs) noexcept
            : Forma(std::move(rhs)), lungime(rhs.lungime), latime(rhs.latime) {
            rhs.lungime = 0.0;
            rhs.latime = 0.0;
        }

        // Copy assignment operator
        Dreptunghi& operator=(const Dreptunghi& rhs) {
            if (this != &rhs) {
                Forma::operator=(rhs);
                lungime = rhs.lungime;
                latime = rhs.latime;
            }
            return *this;
        }

        // Move assignment operator
        Dreptunghi& operator=(Dreptunghi&& rhs) noexcept {
            if (this != &rhs) {
                Forma::operator=(std::move(rhs));
                lungime = rhs.lungime;
                latime = rhs.latime;
                rhs.lungime = 0.0;
                rhs.latime = 0.0;
            }
            return *this;
        }

        // Implementarea functiilor pur virtuale din IForma
        double calculeazaArie() const override {
            return lungime * latime;
        }

        double calculeazaPerimetru() const override {
            return 2.0 * (lungime + latime);
        }

        // Suprascrierea functiei virtuale din Forma
        void afiseaza() const override {
            std::cout << "[Dreptunghi] " << getEticheta()
                      << " | Dimensiuni: " << lungime << " x " << latime
                      << " | Arie: " << calculeazaArie()
                      << " | Perimetru: " << calculeazaPerimetru() << "\n";
        }
    };

    // Functie utilitara care demonstreaza polimorfismul prin interfata IForma
    inline void afiseazaRaportInterfata(const IForma& forma) {
        std::cout << "  -> Raport prin interfata IForma: Arie = "
                  << forma.calculeazaArie()
                  << ", Perimetru = " << forma.calculeazaPerimetru() << "\n";
    }

} // namespace Geometrie

#endif // FORME_HPP