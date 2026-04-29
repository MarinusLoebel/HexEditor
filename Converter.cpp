#include "Converter.h"
#include <iomanip>
#include <sstream>
#include <cctype>

// Konstruktor: Initialisiert Converter-Modul
Converter::Converter() {
}

Converter::~Converter() {
}
// Konvertiert einzelnes Byte zu HEX-String (z.B. 255 -> "FF")
std::string Converter::byteToHex(unsigned char byte) const {
    std::stringstream ss;
    // Formatiert Byte als 2-stellige Großbuchstaben-HEX-Zahl
    ss << std::uppercase << std::hex << std::setw(2) << std::setfill('0') << (int)byte;
    return ss.str();
}
// Konvertiert einzelnes Byte zu Zeichen (druckbar) oder Punkt
std::string Converter::byteToChar(unsigned char byte) const {
    // Überprüft ob Byte druckbar ist (ASCII 32-126)
    if (std::isprint(byte)) {
        return std::string(1, (char)byte);
    }
    return "."; // Nicht-druckbare Bytes als Punkt darstellen
}
// Konvertiert gesamten Buffer zu HEX-String (z.B. [0xFF, 0x01] -> "FF 01")
std::string Converter::bufferToHex(const std::vector<unsigned char>& buffer) const {
    std::string result;
    // Konvertiert jedes Byte zu HEX und hängt es mit Space an
    for (unsigned char byte : buffer) {
        result += byteToHex(byte) + " ";
    }
    return result;
}
// Konvertiert HEX-String zu einzelnem Byte (z.B. "FF" -> 255)
unsigned char Converter::hexToByte(const std::string& hex) const {
    // std::stoi mit Basis 16 parst HEX-String zu Integer
    return (unsigned char)std::stoi(hex, nullptr, 16);
}
// Konvertiert HEX-String zu Buffer (z.B. "FF 01 A2" -> [0xFF, 0x01, 0xA2])
std::vector<unsigned char> Converter::hexToBuffer(const std::string& hex) const {
    std::vector<unsigned char> buffer;
    std::stringstream ss(hex);
    std::string token;
    // Tokenisiert HEX-String durch Spaces und konvertiert jedes Token zu Byte
    while (ss >> token) {
        if (!token.empty()) {
            buffer.push_back(hexToByte(token));
        }
    }

    return buffer;
}