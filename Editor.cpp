#include "Editor.h"
#include <iostream>

// Konstruktor: Initialisiert currentOffset und isModified Flag
Editor::Editor() : currentOffset(0), isModified(false) {}

Editor::~Editor() {}
// Lädt Binärdatei in Buffer und setzt Editor-Status zurück
bool Editor::loadFile(const std::string& path) {
    if (!fileHandler.readFile(path, buffer)) {
        display.showError("Failed to load file: " + path);
        return false;
    }
    filePath = path;
    currentOffset = 0;
    isModified = false;
    display.showInfo("File loaded successfully. Size: " + std::to_string(buffer.size()) + " bytes");
    return true;
}
// Speichert Buffer in Datei und aktualisiert Modified-Flag
bool Editor::saveFile(const std::string& path) {
    if (!fileHandler.writeFile(path, buffer)) {
        display.showError("Failed to save file: " + path);
        return false;
    }
    filePath = path;
    isModified = false;
    display.showInfo("File saved successfully.");
    return true;
}
// Zeigt Buffer in gewähltem Modus an (hex/bin/char)
void Editor::displayCurrentView(const std::string& mode) {
    if (buffer.empty()) {
        display.showError("No file loaded!");
        return;
    }

    if (mode == "hex") {
        display.showHexView(buffer, currentOffset, 16);
    }
    else if (mode == "bin") {
        display.showBinaryView(buffer, currentOffset, 10);
    }
    else if (mode == "char") {
        display.showCharView(buffer, currentOffset, 16);
    }
    else {
        display.showError("Unknown mode: " + mode);
    }
}
// Ändert einzelnes Byte an Position offset zu hexValue
void Editor::editByte(size_t offset, const std::string& hexValue) {
    if (offset >= buffer.size()) {
        display.showError("Offset out of bounds!");
        return;
    }

    try {
        unsigned char newValue = converter.hexToByte(hexValue);
        buffer[offset] = newValue;
        isModified = true;
        display.showInfo("Byte at offset " + std::to_string(offset) + " changed to " + hexValue);
    }
    catch (const std::exception&) {  // Variable 'e' entfernt (wird nicht benutzt)
        display.showError("Invalid hex value: " + hexValue);
    }
}
// Fügt Bytes ab Position offset ein (verschiebt nachfolgende Daten)
void Editor::insertBytes(size_t offset, const std::vector<unsigned char>& data) {
    if (offset > buffer.size()) {
        display.showError("Offset out of bounds!");
        return;
    }

    buffer.insert(buffer.begin() + offset, data.begin(), data.end());
    isModified = true;
    display.showInfo("Inserted " + std::to_string(data.size()) + " bytes at offset " +
        std::to_string(offset));
}

void Editor::deleteBytes(size_t offset, size_t count) {
    if (offset + count > buffer.size()) {
        display.showError("Delete range out of bounds!");
        return;
    }
    // Löscht count Bytes ab Position offset
    buffer.erase(buffer.begin() + offset, buffer.begin() + offset + count);
    isModified = true;
    display.showInfo("Deleted " + std::to_string(count) + " bytes from offset " +
        std::to_string(offset));
}
// Startet Editor mit Datei und Anzeigemodus
void Editor::run(const std::string& filePath, const std::string& mode) {
    display.showInfo("HEX/BIN/CHAR File Editor v1.0");

    if (!loadFile(filePath)) {
        return;
    }

    displayCurrentView(mode);
}
// Gibt aktuelle Puffergröße zurück
size_t Editor::getBufferSize() const {
    return buffer.size();
}
// Gibt Modifikationsstatus zurück
bool Editor::getModifiedStatus() const {
    return isModified;
}