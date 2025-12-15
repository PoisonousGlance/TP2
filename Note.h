#define _CRT_SECURE_NO_WARNINGS
#ifndef NOTE_H
#define NOTE_H

#include <iostream>

class NOTE {
private:
    char* surname;
    char* name;
    char* phone;
    int birthday[3]; // day, month, year

public:
    // Constructors & destructor
    NOTE();
    NOTE(const char* surname, const char* name, const char* phone, int day, int month, int year);
    NOTE(const NOTE& other);
    ~NOTE();

    // Setters
    void setSurname(const char* surname);
    void setName(const char* name);
    void setPhone(const char* phone);
    void setBirthday(int day, int month, int year);

    // Getters
    const char* getSurname() const;
    const char* getName() const;
    const char* getPhone() const;
    const int* getBirthday() const;

    // Operators
    NOTE& operator=(const NOTE& other);
    bool operator<(const NOTE& other) const;

    friend std::ostream& operator<<(std::ostream& out, const NOTE& note);
    friend std::istream& operator>>(std::istream& in, NOTE& note);
};

#endif
