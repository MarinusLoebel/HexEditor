#include "ArgParser.h"
#include <iostream>

// Konstruktor: Initialisiert Argument Parser mit Standard-Werten
// Standard: Keine Datei, HEX-Modus als Default
ArgParser::ArgParser() : filePath(""), mode("hex") {
}

ArgParser::~ArgParser() {
}
// Parst Kommandozeilen-Argumente: Dateipath (erforderlich) + optionaler Modus
// Rückgabe: true bei erfolgreicher Validierung, false bei Fehler
bool ArgParser::parseArguments(int argc, char* argv[]) {
    // Überprüft ob Mindestanzahl Argumente vorhanden (argv[0]=Programm, argv[1]=Datei)
    if (argc < 2) {
        showUsage();
        return false;
    }
    // Setzt Dateipfad aus erstem Argument
    filePath = argv[1];
    // Überprüft optionales zweites Argument für Anzeigemodus
    if (argc >= 3) {
        mode = argv[2];
        if (mode != "hex" && mode != "bin" && mode != "char") {
            std::cout << "Invalid mode: " << mode << std::endl;
            showUsage();
            return false;
        }
    }

    return true;
}
// Getter: Gibt geparsten Dateipfad zurück
std::string ArgParser::getFilePath() const {
    return filePath;
}
// Getter: Gibt geparsten Anzeigemodus zurück ("hex", "bin" oder "char")
std::string ArgParser::getMode() const {
    return mode;
}
// Zeigt Verwendungsanleitung bei falscher Eingabe oder Fehler
void ArgParser::showUsage() const {
    std::cout << "Usage: HexEditor <filepath> [mode]" << std::endl;
    std::cout << "Modes: hex (default), bin, char" << std::endl;
}