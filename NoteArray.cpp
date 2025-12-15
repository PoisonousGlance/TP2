#define _CRT_SECURE_NO_WARNINGS
#include "NoteArray.h"
#include <iostream>
#include <stdexcept>

// Default constructor
NoteArray::NoteArray() : notes(nullptr), size(0) {
    std::cout << "NoteArray: default constructor called" << std::endl;
}

// Copy constructor
NoteArray::NoteArray(const NoteArray& other) : notes(nullptr), size(other.size) {
    std::cout << "NoteArray: copy constructor called" << std::endl;
    if (size > 0) {
        notes = new NOTE[size];
        for (int i = 0; i < size; ++i) {
            notes[i] = other.notes[i];
        }
    }
}

// Destructor
NoteArray::~NoteArray() {
    std::cout << "NoteArray: destructor called" << std::endl;
    delete[] notes;
}

// Assignment operator
NoteArray& NoteArray::operator=(const NoteArray& other) {
    if (this != &other) {
        delete[] notes;
        size = other.size;
        notes = nullptr;
        if (size > 0) {
            notes = new NOTE[size];
            for (int i = 0; i < size; ++i) {
                notes[i] = other.notes[i];
            }
        }
    }
    return *this;
}

// Get size
int NoteArray::getSize() const {
    return size;
}

// Get element (modifiable)
NOTE& NoteArray::getAt(int index) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Index out of range in getAt");
    return notes[index];
}

// Get element (const)
const NOTE& NoteArray::getAt(int index) const {
    if (index < 0 || index >= size)
        throw std::out_of_range("Index out of range in getAt const");
    return notes[index];
}

// Add NOTE at specific index
void NoteArray::addAt(const NOTE& note, int index) {
    if (index < 0 || index > size)
        throw std::out_of_range("Index out of range in addAt");

    NOTE* newArray = new NOTE[size + 1];

    for (int i = 0; i < index; ++i)
        newArray[i] = notes[i];

    newArray[index] = note;

    for (int i = index; i < size; ++i)
        newArray[i + 1] = notes[i];

    delete[] notes;
    notes = newArray;
    size++;
}

// Remove NOTE at index
void NoteArray::removeAt(int index) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Index out of range in removeAt");

    NOTE* newArray = nullptr;
    if (size > 1) {
        newArray = new NOTE[size - 1];
        for (int i = 0, j = 0; i < size; ++i) {
            if (i == index) continue;
            newArray[j++] = notes[i];
        }
    }

    delete[] notes;
    notes = newArray;
    size--;
}

// Sort alphabetically
void NoteArray::sortAlphabetically() {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (notes[j + 1] < notes[j]) {
                NOTE temp = notes[j];
                notes[j] = notes[j + 1];
                notes[j + 1] = temp;
            }
        }
    }
}

// Print all notes
void NoteArray::printAll() const {
    if (size == 0) {
        std::cout << "No records available." << std::endl;
        return;
    }
    for (int i = 0; i < size; ++i) {
        std::cout << i << ": " << notes[i] << std::endl;
    }
}

// Print notes by birth month
void NoteArray::printByBirthMonth(int month) const {
    if (month < 1 || month > 12)
        throw std::invalid_argument("Invalid month value");

    bool found = false;
    for (int i = 0; i < size; ++i) {
        const int* bd = notes[i].getBirthday();
        if (bd[1] == month) {
            std::cout << notes[i] << std::endl;
            found = true;
        }
    }

    if (!found) {
        std::cout << "No people with birthdays in this month." << std::endl;
    }
}
