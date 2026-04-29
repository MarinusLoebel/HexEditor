#pragma once

#include <string>
#include <vector>

// Parst Kommandozeilen-Argumente für Programm-Start
// Ermöglicht direktes Laden einer Datei mit vordefinierten Anzeigemodus

class ArgParser {
private:
    std::string filePath; // Pfad der Datei aus Kommandozeile
    std::string mode;  // "hex", "bin", "char"

public:
    ArgParser();
    ~ArgParser();

    bool parseArguments(int argc, char* argv[]); // Parst Kommandozeilen-Argumente und validiert sie
    std::string getFilePath() const; // Gibt den geparsten Dateipfad zurück
    std::string getMode() const; // Gibt den geparsten Anzeigemodus zurück
    void showUsage() const; // Zeigt Verwendungsanleitung für Kommandozeilen-Syntax
};

