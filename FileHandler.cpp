#include "FileHandler.h"
#include <iostream>
#include <filesystem>

// Konstruktor: Initialisiert Datei-Streams
FileHandler::FileHandler() {
}
// Destruktor: Schließt offene Datei-Streams
FileHandler::~FileHandler() {
    if (inputFile.is_open()) inputFile.close();
    if (outputFile.is_open()) outputFile.close();
}
// Liest Binärdatei sequenziell in Buffer
bool FileHandler::readFile(const std::string& path, std::vector<unsigned char>& buffer) {
    // Überprüft, ob Datei existiert
    if (!fileExists(path)) {
        std::cout << "File not found: " << path << std::endl;
        return false;
    }
    // Öffnet Datei im Binär-Modus
    inputFile.open(path, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cout << "Cannot open file: " << path << std::endl;
        return false;
    }
    // Liest Bytes einzeln und speichert in Buffer
    buffer.clear();
    unsigned char byte;
    while (inputFile.read(reinterpret_cast<char*>(&byte), 1)) {
        buffer.push_back(byte);
    }

    inputFile.close();
    return true;
}
// Schreibt Buffer-Inhalt in neue/überschriebene Binärdatei
bool FileHandler::writeFile(const std::string& path, const std::vector<unsigned char>& buffer) {
    outputFile.open(path, std::ios::binary);  // Öffnet Datei im Binär-Modus (überschreibt existierende Datei)
    if (!outputFile.is_open()) {
        std::cout << "Cannot create file: " << path << std::endl;
        return false;
    }
    // Schreibt alle Bytes aus Buffer sequenziell
    for (unsigned char byte : buffer) {
        outputFile.write(reinterpret_cast<const char*>(&byte), 1);
    }

    outputFile.close();
    return true;
}
// Überprüft mittels std::filesystem, ob Datei existiert
bool FileHandler::fileExists(const std::string& path) const {
    return std::filesystem::exists(path);
}
// Gibt Dateigröße in Bytes zurück (oder 0 wenn nicht existiert)
size_t FileHandler::getFileSize(const std::string& path) const {
    if (!fileExists(path)) return 0;
    return std::filesystem::file_size(path);
}