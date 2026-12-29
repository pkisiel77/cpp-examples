#include <iostream>
#include <string>

class Konto
{
public:
    Konto(std::string wlasciciel, double saldo)
    {
        this->wlasciciel = wlasciciel;
        this->saldo = saldo;
    }

    Konto(const Konto& inne)
    {
        std::cout << "Kopiowanie konta: " << inne.wlasciciel << std::endl;
        wlasciciel = inne.wlasciciel;
        saldo = inne.saldo;
    }

    // Klasa ma wlasny konstruktor kopiujacy, wiec potrzebuje tez operatora
    // przypisania. Bez niego -Wextra ostrzega przy "trzecie = pierwsze".
    Konto& operator=(const Konto& inne)
    {
        std::cout << "Przypisanie konta: " << inne.wlasciciel << std::endl;
        wlasciciel = inne.wlasciciel;
        saldo = inne.saldo;
        return *this;
    }

    std::string pobierzWlasciciela() const
    {
        return wlasciciel;
    }

    double pobierzSaldo() const
    {
        return saldo;
    }

    void wplac(double kwota)
    {
        if (kwota > 0)
        {
            saldo += kwota;
        }
    }

private:
    std::string wlasciciel;
    double saldo;
};

int main()
{
    Konto pierwsze("Anna", 100);
    Konto drugie = pierwsze;

    drugie.wplac(50);

    Konto trzecie("Bartek", 0);
    trzecie = pierwsze;

    std::cout << pierwsze.pobierzWlasciciela() << ": " << pierwsze.pobierzSaldo() << std::endl;
    std::cout << drugie.pobierzWlasciciela() << ": " << drugie.pobierzSaldo() << std::endl;
    std::cout << trzecie.pobierzWlasciciela() << ": " << trzecie.pobierzSaldo() << std::endl;

    return 0;
}
