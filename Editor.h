#pragma once

#include <string>
#include <vector>
#include "FileHandler.h"
#include "Converter.h"
#include "Display.h"

// Hauptklasse für Hex-Editor Funktionalität
// Verwaltet Dateioperationen, Konvertierung und Anzeige

class Editor {
private:   // Komponenten für Dateibearbeitung
    FileHandler fileHandler;  // Lädt/Speichert Dateien
    Converter converter;   // Konvertiert zwischen HEX/BIN/CHAR
    Display display;   // Zeigt Daten in verschiedenen Modi an
    std::vector<unsigned char> buffer;  // Puffer für aktuelle Dateidaten
    std::string filePath;  // Pfad der aktuell geöffneten Datei
    size_t currentOffset;   // Aktuelle Position im Buffer
    bool isModified;  // Flag ob Datei verändert wurde

public:
    Editor();
    ~Editor();
    // Dateioperationen
    bool loadFile(const std::string& path);
    bool saveFile(const std::string& path);  
    void displayCurrentView(const std::string& mode);  // Zeigt Datei in hex/bin/char
    void editByte(size_t offset, const std::string& hexValue);  // Ändert ein Byte
    void insertBytes(size_t offset, const std::vector<unsigned char>& data);  // Fügt Bytes ein
    void deleteBytes(size_t offset, size_t count);  // Löscht Bytes
    // Hilfsfunktionen
    void run(const std::string& filePath, const std::string& mode);
    size_t getBufferSize() const;
    bool getModifiedStatus() const;
};