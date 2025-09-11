#include "nTeilchen.h"
#include <string>

nTeilchen::nTeilchen(std::string& datei)
{
    std::ifstream ifs(datei);
    try
    {        
        if (!ifs.is_open()) 
        {
            throw std::runtime_error("Datei nicht gefunden.\n");
        }
    }

    catch (std::runtime_error err)
    {
        std::cerr << err.what();
    }

    ifs >> f >> teilchen >> schritte;

    ladung.resize(teilchen);
    fill(ladung.begin(), ladung.end(), 0.0);
    
    ort.resize(teilchen);
    fill(ort.begin(), ort.end(), anfang);

    geschwindigkeit.resize(teilchen);
    fill(geschwindigkeit.begin(), geschwindigkeit.end(), anfang);

    beschleunigung.resize(teilchen);
    fill(beschleunigung.begin(), beschleunigung.end(), anfang);

    for (int i = 0; i < teilchen; ++i) 
    {
        ifs >> ladung[i] >> ort[i] >> geschwindigkeit[i] >> beschleunigung[i];
    }

    std::cout << "Dateiinhalt: " << datei << '\n';
    std::cout << f << ' ' << teilchen << ' ' << schritte << '\n';

    for (int i = 0; i < teilchen; ++i) 
    {
        std::cout << std::setprecision(6) << std::setw(9) << ladung[i] << '\n';
        std::cout << std::setprecision(6) << std::setw(9) << ort[i] << '\n';
        std::cout << std::setprecision(6) << std::setw(9) << geschwindigkeit[i] << '\n';
        std::cout << std::setprecision(6) << std::setw(9) << beschleunigung[i] << '\n';
    }
}

void nTeilchen::berechneBeschleunigung()
{
    for (int i = 0; i < teilchen; ++i) 
    {
        beschleunigung[i] = anfang;
        for (int j = 0; j < teilchen; ++j) 
        {
            if (i != j) 
            {
                double E = f * ladung[j] / pow((ort[i] - ort[j]).norm(), 3);
                beschleunigung[i] = beschleunigung[i] + (ort[j] - ort[i]) * E;
            }
        }
    }  
}

void nTeilchen::berechneGeschwindigkeit()
{
    for (int i = 0; i < teilchen; ++i) 
    {
        geschwindigkeit[i] = geschwindigkeit[i] + beschleunigung[i];
    }
}

void nTeilchen::berechneOrt()
{
    for (int i = 0; i < teilchen; ++i) 
    {
        ort[i] = ort[i] + geschwindigkeit[i] + beschleunigung[i] * 0.5;
    }
}

void nTeilchen::stossProblem()
{
    for (int i = 0; i < teilchen; ++i)
    {
        for (int j = i + 1; j < teilchen; ++j)
        {
            if (ort[i] == ort[j])
            {
                std::swap(geschwindigkeit[i], geschwindigkeit[j]);
            }
        }
    }
}

void nTeilchen::simulieren()
{
    berechneBeschleunigung();
    berechneGeschwindigkeit();
    berechneOrt();
    stossProblem();
}

std::ostream& operator<<(std::ostream& os, nTeilchen& nT)
{
    std::cout << ":       x           y           z     |     gx          gy          gz     |     bx          by          bz\n";
    std::cout << "\t   +-------------------------------------+------------------------------------+----------------------------------\n";
    
    for (int i = 0; i < nT.teilchen; ++i) 
    {
        std::string ss;
        nT.ladung[i] < 0 ? ss = "Elektron " : ss = "Positron ";
        
        os << ss << i + 1 << " : ";
        os << std::setprecision(6) << std::setw(10) << nT.ort[i];
        os << "  |";
        os << std::setprecision(6) << std::setw(10) << nT.geschwindigkeit[i];
        os << "  |";
        os << std::setprecision(6) << std::setw(10) << nT.beschleunigung[i];
        os << '\n';
    }
    return os;
}
void nTeilchen::loesche(nTeilchen& nT)
{
    for (int i = 1; i <= nT.get_teilchen(); ++i)
    {
        std::string str { "rm daten/Ort_" };      
        str += std::to_string(i);
        const char* befehl = str.c_str();
        system(befehl);

        str = "rm daten/Geschwindigkeit_";
        str += std::to_string(i);
        befehl = str.c_str();
        system(befehl);
        
        str = "rm daten/Beschleunigung_";
        str += std::to_string(i);
        befehl = str.c_str();
        system(befehl);
    }
}

void nTeilchen::ausgabe(nTeilchen& nT)
{
    std::ofstream datei;

    for (int i = 0; i < nT.teilchen; ++i)
    {
        std::string ot{ "daten/Ort_" };
        std::string ge{ "daten/Geschwindigkeit_" };
        std::string be{ "daten/Beschleunigung_"  };

        ot += std::to_string(i + 1);
        ge += std::to_string(i + 1);
        be += std::to_string(i + 1);

        datei.open(ot, std::ofstream::app);
        datei << nT.ort[i] << std::endl;
        datei.close();
        
        datei.open(ge, std::ofstream::app);
        datei << nT.geschwindigkeit[i].norm() << std::endl;
        datei.close();
        
        datei.open(be, std::ofstream::app);
        datei << nT.beschleunigung[i].norm() << std::endl;
        datei.close();
    }
}

void nTeilchen::gnuplot()
{
    std::string gnu
    {
        "set title \"Teilchenbewegung\"\n"
        "set term pngcairo\n"
        "set output \"daten/ort.png\"\n"   
        "set xlabel \"x/cm\"\n"
        "set ylabel \"y/cm\"\n"
        "set zlabel \"z/cm  \"\n"
        "set grid\n"
        "splot \"daten/Ort_1\" title \"Elektron 1\",\\\n"
        "      \"daten/Ort_2\" title \"Elektron 2\",\\\n"
        "      \"daten/Ort_3\" title \"Elektron 3\",\\\n"
        "      \"daten/Ort_4\" title \"Positron 4\"\n"
    };
  
    std::ofstream datei;
    datei.open("daten/ort.pln");
    datei << gnu;
    datei.close();

    gnu =
    {
        "set title \"Teilchengeschwindigkeit\"\n"
        "set term pngcairo\n"
        "set output \"daten/geschw.png\"\n" 
        "set xlabel \"Anzahl der Zyklen\"\n"
        "set ylabel \"||g||/cm/s\"\n"
        "set grid\n"
        "#set key left top\n"
        "plot \"daten/Geschwindigkeit_1\" title \"Elektron 1\",\\\n"
        "     \"daten/Geschwindigkeit_2\" title \"Elektron 2\",\\\n"
        "     \"daten/Geschwindigkeit_3\" title \"Elektron 3\",\\\n"
        "     \"daten/Geschwindigkeit_4\" title \"Positron 4\""
    };

    datei.open("daten/geschw.pln");
    datei << gnu;
    datei.close();

    gnu =
    {
        "set title \"Teilchenbeschleunigung\"\n"
        "set term pngcairo\n"
        "set output \"daten/beschl.png\"\n" 
        "set xlabel \"Anzahl der Zyklen\"\n"
        "set ylabel \"||b||/cm/s^2\"\n"
        "set grid\n"
        "#set key left top\n"
        "plot \"daten/Beschleunigung_1\" title \"Elektron 1\",\\\n"
        "     \"daten/Beschleunigung_2\" title \"Elektron 2\",\\\n"
        "     \"daten/Beschleunigung_3\" title \"Elektron 3\",\\\n"
        "     \"daten/Beschleunigung_4\" title \"Positron 4\""
    };
  
    datei.open("daten/beschl.pln");
    datei << gnu;
    datei.close();
}
