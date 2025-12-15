#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include "NoteArray.h"
#include "FileProcessor.h"
#include "Exceptions.h"

void printMenu() {
    std::cout << "\n--- MENU ---\n";
    std::cout << "1. Add new note\n";
    std::cout << "2. Remove note\n";
    std::cout << "3. Edit note\n";
    std::cout << "4. Print all notes\n";
    std::cout << "5. Sort notes alphabetically\n";
    std::cout << "6. Print notes by birth month\n";
    std::cout << "7. Process text file (task 2)\n";
    std::cout << "0. Exit\n";
    std::cout << "Choose: ";
}

int main() {
    NoteArray notes;
    FileProcessor processor;

    int choice = -1;

    while (choice != 0) {
        printMenu();
        std::cin >> choice;

        try {
            if (choice == 1) {
                NOTE note;
                std::cin >> note;
                int index;
                std::cout << "Enter position to insert (0 - " << notes.getSize() << "): ";
                std::cin >> index;
                notes.addAt(note, index);
            }
            else if (choice == 2) {
                int index;
                std::cout << "Enter index to remove: ";
                std::cin >> index;
                notes.removeAt(index);
            }
            else if (choice == 3) {
                int index;
                std::cout << "Enter index to edit: ";
                std::cin >> index;
                NOTE& note = notes.getAt(index);
                std::cin >> note;
            }
            else if (choice == 4) {
                notes.printAll();
            }
            else if (choice == 5) {
                notes.sortAlphabetically();
                std::cout << "Sorted successfully." << std::endl;
            }
            else if (choice == 6) {
                int month;
                std::cout << "Enter month (1-12): ";
                std::cin >> month;
                notes.printByBirthMonth(month);
            }
            else if (choice == 7) {
                char filename[256];
                std::cout << "Enter filename: ";
                std::cin >> filename;
                processor.processFile(filename);
            }
            else if (choice == 0) {
                std::cout << "Exiting program..." << std::endl;
            }
            else {
                std::cout << "Invalid menu option." << std::endl;
            }
        }
        catch (const BaseException& e) {
            std::cout << "Custom exception: " << e.what() << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Standard exception: " << e.what() << std::endl;
        }
    }

    return 0;
}
