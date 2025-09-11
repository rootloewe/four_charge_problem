#include <vector>
#include <algorithm>
#include <fstream>
#include <math.h>

#include "Vektor.h"

extern const Vektor anfang;

#ifndef NTEILCHEN_H_
#define NTEILCHEN_H_

class nTeilchen 
{
    double f;
    int teilchen;
    int schritte;
    std::vector<double> ladung;
    std::vector<Vektor> ort;
    std::vector<Vektor> geschwindigkeit;
    std::vector<Vektor> beschleunigung;

    void berechneBeschleunigung();
    void berechneGeschwindigkeit();
    void berechneOrt(); 
    void stossProblem();

public:
    nTeilchen() = delete;
    nTeilchen(std::string& Datei);
   
    int get_schritte() { return schritte; }
    int get_teilchen() { return teilchen; }
    void simulieren();
    void loesche(nTeilchen&);
    void ausgabe(nTeilchen&);
    void gnuplot();
    friend std::ostream& operator<<(std::ostream&, nTeilchen&);
};

std::ostream& operator<<(std::ostream&, nTeilchen&);

#endif  //NTEILCHEN_H_
