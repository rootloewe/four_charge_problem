/**
 * @brief Simmuliert 4 geladene Teilchen im Raum
 * entstanden 2017 ingenieurbuero_std
 * benötigt gnuplot und startwerte.txt
 */

#include <locale>
#include <iomanip>
#include <typeinfo>
#include <vector>
#include <string>

#include "Vektor.h"
#include "nTeilchen.h"

const Vektor anfang{0.0, 0.0, 0.0};

 
int main()
{
    setlocale(LC_ALL, "german");
    std::cout << "Vereinfacht nummerisch mit 4 Teilchen im IR³ in semiklassischer Näherung.\n";

    std::string Datei = "daten/Startwerte.txt";
    nTeilchen nT(Datei);
    
    nT.loesche(nT);
        
    for (int i = 0; i < nT.get_schritte(); ++i) 
    {
        std::string leer = " ";
        i + 1 <= 9 ? leer += " " : leer;
        std::cout << "\nSchritt " << i + 1 << leer;
        nT.simulieren();
        std::cout << nT;
        nT.ausgabe(nT);
    }
    
    std::cout << "\nUnd nun entsprechende Diagramme dazu\n";
    
    nT.gnuplot(); 
    
    system("gnuplot daten/ort.pln");
    system("gnuplot daten/geschw.pln");
    system("gnuplot daten/beschl.pln");

    return 0;
}
