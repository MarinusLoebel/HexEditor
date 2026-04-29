#pragma once

#include <string>
#include <vector>
#include <fstream>
// Verwaltet alle Datei-Input/Output Operationen
// Lädt Binärdateien und speichert bearbeitete Daten
class FileHandler {
private:
    std::string filePath;  // Pfad der aktuellen Datei
    std::ifstream inputFile;  // Input-Stream für Dateilesevorgänge
    std::ofstream outputFile;  // Output-Stream für Dateischreibvorgänge


public:
    FileHandler();
    ~FileHandler();

    bool readFile(const std::string& path, std::vector<unsigned char>& buffer);  // Liest Binärdatei komplett in Buffer
    bool writeFile(const std::string& path, const std::vector<unsigned char>& buffer); // Schreibt Buffer in neue Datei
    bool fileExists(const std::string& path) const;  // Prüft ob Datei existiert
    size_t getFileSize(const std::string& path) const;  // Ermittelt Dateigröße in Bytes
};

