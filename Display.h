#pragma once

#include <string>
#include <vector>

// Handhabt die Anzeige von Dateidaten in verschiedenen Formaten
// Zeigt HEX, Binär und Zeichendarstellung an

class Display {
public:
    Display();
    ~Display();

    void showHexView(const std::vector<unsigned char>& buffer, size_t offset = 0, size_t lines = 16) const;   // Zeigt Daten in hexadezimaler Form (z.B. "FF 42 A3")
    void showBinaryView(const std::vector<unsigned char>& buffer, size_t offset = 0, size_t lines = 16) const;  // Zeigt Daten in binärer Form (z.B. "11111111 01000010")
    void showCharView(const std::vector<unsigned char>& buffer, size_t offset = 0, size_t lines = 16) const;  // Zeigt Daten als lesbare Zeichen (mit UTF-8 Unterstützung für Umlaute)
    void showMenu() const;  // Zeigt Hauptmenü mit allen Optionen
    void showError(const std::string& message) const;  // Gibt Fehlermeldung aus
    void showInfo(const std::string& message) const;  // Gibt Informationsmeldung aus
};

