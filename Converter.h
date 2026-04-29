#pragma once

#include <string>
#include <vector>

// Konvertiert zwischen verschiedenen Datenformaten
// HEX <-> Byte, HEX <-> Buffer, Byte <-> Char

class Converter {
public:
    Converter();
    ~Converter();

    std::string byteToHex(unsigned char byte) const; // Konvertiert einzelnes Byte zu HEX-String (z.B. 255 → "FF")
    std::string byteToChar(unsigned char byte) const; // Konvertiert einzelnes Byte zu Zeichen (druckbar oder Platzhalter)
    std::string bufferToHex(const std::vector<unsigned char>& buffer) const; // Konvertiert kompletten Buffer zu HEX-String mit Separatoren
    unsigned char hexToByte(const std::string& hex) const; // Konvertiert HEX-String zu Byte (z.B. "FF" → 255)
    std::vector<unsigned char> hexToBuffer(const std::string& hex) const; // Konvertiert HEX-String zu Buffer (mehrere Bytes)
};

