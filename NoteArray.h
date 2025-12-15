#define _CRT_SECURE_NO_WARNINGS
#ifndef NOTEARRAY_H
#define NOTEARRAY_H

#include "Note.h"

class NoteArray {
private:
    NOTE* notes;
    int size;

public:
    // Constructors & destructor
    NoteArray();
    NoteArray(const NoteArray& other);
    ~NoteArray();

    // Array management
    int getSize() const;
    void addAt(const NOTE& note, int index);
    void removeAt(int index);
    NOTE& getAt(int index);
    const NOTE& getAt(int index) const;

    // Operations
    void sortAlphabetically();
    void printAll() const;
    void printByBirthMonth(int month) const;

    // Assignment operator
    NoteArray& operator=(const NoteArray& other);
};

#endif
