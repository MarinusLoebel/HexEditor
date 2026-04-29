#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <windows.h>
#include "Editor.h"
#include "ArgParser.h"

void showMenu();

// Zeigt das Hauptmenue mit allen Optionen
void showMenu() {
    std::cout << "\n========== HEX EDITOR MENÜ ==========\n";
    std::cout << "1. Datei laden\n";
    std::cout << "2. Ansicht ändern (hex/bin/char)\n";
    std::cout << "3. Byte bearbeiten\n";
    std::cout << "4. Bytes einfügen\n";
    std::cout << "5. Bytes löschen\n";
    std::cout << "6. Datei speichern\n";
    std::cout << "7. Beenden\n";
    std::cout << "Wahl: ";
}

int main(int argc, char* argv[]) {
    // UTF-8 für Windows Console aktivieren
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Editor-Instanz und Variablen für aktuelle Datei/Modus
    Editor editor;
    std::string filePath, mode = "hex";
    int choice;

    std::cout << "========== HEX/BIN/CHAR FILE EDITOR v1.0 ==========\n";

    // Standard-Testdatei laden
    filePath = "test.bin";
    std::cout << "Lade " << filePath << "...\n";

    if (!editor.loadFile(filePath)) {
        std::cerr << "Fehler: Datei konnte nicht geladen werden!\n";
        return 1;
    }

    // Hauptschleife für Benutzereingaben
    while (true) {
        showMenu();
        std::cin >> choice;
        std::cin.ignore();  // Newline aus Input-Puffer entfernen

        switch (choice) {
        case 1: {
            std::cout << "Neue Datei laden: ";  // Neue Datei laden
            std::getline(std::cin, filePath);
            editor.loadFile(filePath);
            break;
        }

        case 2: {
            std::cout << "Modus (hex/bin/char): ";  // Ansichtsmodus ändern (hex/bin/char)
            std::getline(std::cin, mode);
            editor.displayCurrentView(mode);
            break;
        }

        case 3: {
            std::cout << "Offset eingeben: ";  // Einzelnes Byte an Position ändern
            size_t offset;
            std::cin >> offset;
            std::cin.ignore();

            std::cout << "Hex-Wert eingeben (z.B. 'FF'): ";
            std::string hexValue;
            std::getline(std::cin, hexValue);

            editor.editByte(offset, hexValue);
            editor.displayCurrentView(mode);
            break;
        }

        case 4: {
            std::cout << "Offset eingeben: ";   // Text/Bytes an Position einfügen
            size_t offset;
            std::cin >> offset;
            std::cin.ignore();

            std::cout << "Text eingeben: ";
            std::string text;
            std::getline(std::cin, text);

            std::vector<unsigned char> data(text.begin(), text.end());
            editor.insertBytes(offset, data);
            editor.displayCurrentView(mode);
            break;
        }

        case 5: {
            std::cout << "Offset eingeben: ";  // Bytes ab Position löschen
            size_t offset;
            std::cin >> offset;

            std::cout << "Anzahl Bytes zu löschen: ";
            size_t count;
            std::cin >> count;
            std::cin.ignore();

            editor.deleteBytes(offset, count);
            editor.displayCurrentView(mode);
            break;
        }

        case 6: {
            std::cout << "Datei speichern unter: ";  // Bearbeitete Datei speichern
            std::string savePath;
            std::getline(std::cin, savePath);
            editor.saveFile(savePath);
            break;
        }

        case 7: {
            std::cout << "Auf Wiedersehen!\n";  // Programm beenden
            return 0;
        }

        default:
            std::cout << "Ungültige Wahl!\n";
        }
    }

    return 0;
}