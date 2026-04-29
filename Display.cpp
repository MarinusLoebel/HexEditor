#include "Display.h"
#include <iostream>
#include <iomanip>

// Konstruktor: Initialisiert Display-Modul
Display::Display() {
}

Display::~Display() {
}
// Zeigt Buffer in HEX-Format: Offset + 16 Bytes pro Zeile
void Display::showHexView(const std::vector<unsigned char>& buffer, size_t offset, size_t lines) const {
    size_t bytesPerLine = 16;
    size_t startByte = offset * bytesPerLine;
    size_t endByte = startByte + (lines * bytesPerLine);
    // Begrenzt endByte auf tatsächliche Puffergröße
    if (endByte > buffer.size()) endByte = buffer.size();
    // Iteriert durch Zeilen und formatiert HEX-Ausgabe
    for (size_t i = startByte; i < endByte; i += bytesPerLine) {
        std::cout << std::hex << std::setw(8) << std::setfill('0') << i << ": ";
        // Gibt Bytes hexadezimal mit 2 Ziffern aus
        for (size_t j = i; j < i + bytesPerLine && j < endByte; j++) {
            std::cout << std::hex << std::setw(2) << std::setfill('0')
                << (int)buffer[j] << " ";
        }
        std::cout << std::endl;
    }
}
// Zeigt Buffer in BINARY-Format: Offset + 8 Bytes pro Zeile (je Byte 8 Bits)
void Display::showBinaryView(const std::vector<unsigned char>& buffer, size_t offset, size_t lines) const {
    size_t bytesPerLine = 8;
    size_t startByte = offset * bytesPerLine;
    size_t endByte = startByte + (lines * bytesPerLine);

    // Begrenzt endByte auf tatsächliche Puffergröße
    if (endByte > buffer.size()) endByte = buffer.size();

    // Iteriert durch Bytes und konvertiert zu Binär
    for (size_t i = startByte; i < endByte; i++) {
        if (i % bytesPerLine == 0) {
            std::cout << std::hex << std::setw(8) << std::setfill('0') << i << ": ";
        }
        // Konvertiert Byte zu 8-Bit Binär-String 
        unsigned char byte = buffer[i];
        for (int j = 7; j >= 0; j--) {
            std::cout << ((byte >> j) & 1);
        }
        std::cout << " ";

        // Zeilenumbruch nach 8 Bytes
        if ((i + 1) % bytesPerLine == 0) std::cout << std::endl;
    }
    std::cout << std::endl;
}
// Zeigt Buffer im CHAR-Format: Offset + 32 Bytes pro Zeile (druckbare Zeichen/UTF-8)
void Display::showCharView(const std::vector<unsigned char>& buffer, size_t offset, size_t lines) const {
    size_t bytesPerLine = 32;
    size_t startByte = offset * bytesPerLine;
    size_t endByte = startByte + (lines * bytesPerLine);

    // Begrenzt endByte auf tatsächliche Puffergröße
    if (endByte > buffer.size()) endByte = buffer.size();

    for (size_t i = startByte; i < endByte; i += bytesPerLine) {
        std::cout << std::hex << std::setw(8) << std::setfill('0') << i << ": ";

        // Gibt druckbare ASCII-Zeichen aus, sonst Punkt
        // ASCII 32-126 + UTF-8 Umlaute (128-255)
        for (size_t j = i; j < i + bytesPerLine && j < endByte; j++) {
            unsigned char byte = buffer[j];
            if ((byte >= 32 && byte < 127) || byte >= 128) {
                std::cout << (char)byte;
            }
            else {
                std::cout << ".";
            }
        }
        std::cout << std::endl;
    }
}
// Zeigt Hauptmenü mit allen verfügbaren Funktionen
void Display::showMenu() const {
    std::cout << "\n=== HEX EDITOR MENU ===" << std::endl;
    std::cout << "1. View HEX" << std::endl;
    std::cout << "2. View BINARY" << std::endl;
    std::cout << "3. View CHAR" << std::endl;
    std::cout << "4. Edit Byte" << std::endl;
    std::cout << "5. Insert Bytes" << std::endl;
    std::cout << "6. Delete Bytes" << std::endl;
    std::cout << "7. Save File" << std::endl;
    std::cout << "8. Exit" << std::endl;
    std::cout << "========================" << std::endl;
}
// Zeigt Fehlermeldung mit [ERROR]
void Display::showError(const std::string& message) const {
    std::cout << "[ERROR] " << message << std::endl;
}
// Zeigt Informationsmeldung mit [INFO]
void Display::showInfo(const std::string& message) const {
    std::cout << "[INFO] " << message << std::endl;
}