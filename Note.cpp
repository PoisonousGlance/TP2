#define _CRT_SECURE_NO_WARNINGS
#include "Note.h"
#include <cstring>
#include <stdexcept>

// Default constructor
NOTE::NOTE() {
    std::cout << "NOTE: default constructor called" << std::endl;
    surname = nullptr;
    name = nullptr;
    phone = nullptr;
    birthday[0] = birthday[1] = birthday[2] = 0;
}

// Constructor with parameters
NOTE::NOTE(const char* s, const char* n, const char* p, int day, int month, int year) {
    std::cout << "NOTE: constructor with parameters called" << std::endl;

    surname = nullptr;
    name = nullptr;
    phone = nullptr;

    setSurname(s);
    setName(n);
    setPhone(p);
    setBirthday(day, month, year);
}

// Copy constructor
NOTE::NOTE(const NOTE& other) {
    std::cout << "NOTE: copy constructor called" << std::endl;

    surname = nullptr;
    name = nullptr;
    phone = nullptr;

    setSurname(other.surname);
    setName(other.name);
    setPhone(other.phone);
    birthday[0] = other.birthday[0];
    birthday[1] = other.birthday[1];
    birthday[2] = other.birthday[2];
}

// Destructor
NOTE::~NOTE() {
    std::cout << "NOTE: destructor called" << std::endl;
    delete[] surname;
    delete[] name;
    delete[] phone;
}

// Setters
void NOTE::setSurname(const char* s) {
    if (!s) throw std::invalid_argument("Surname cannot be null");
    delete[] surname;
    surname = new char[strlen(s) + 1];
    strcpy(surname, s);
}

void NOTE::setName(const char* n) {
    if (!n) throw std::invalid_argument("Name cannot be null");
    delete[] name;
    name = new char[strlen(n) + 1];
    strcpy(name, n);
}

void NOTE::setPhone(const char* p) {
    if (!p) throw std::invalid_argument("Phone cannot be null");
    delete[] phone;
    phone = new char[strlen(p) + 1];
    strcpy(phone, p);
}

void NOTE::setBirthday(int day, int month, int year) {
    if (day <= 0 || day > 31 || month <= 0 || month > 12 || year <= 0)
        throw std::invalid_argument("Invalid birthday date");
    birthday[0] = day;
    birthday[1] = month;
    birthday[2] = year;
}

// Getters
const char* NOTE::getSurname() const { return surname; }
const char* NOTE::getName() const { return name; }
const char* NOTE::getPhone() const { return phone; }
const int* NOTE::getBirthday() const { return birthday; }

// Assignment operator
NOTE& NOTE::operator=(const NOTE& other) {
    if (this != &other) {
        setSurname(other.surname);
        setName(other.name);
        setPhone(other.phone);
        birthday[0] = other.birthday[0];
        birthday[1] = other.birthday[1];
        birthday[2] = other.birthday[2];
    }
    return *this;
}

// Comparison operator (alphabetical by surname, then name)
bool NOTE::operator<(const NOTE& other) const {
    int res = strcmp(surname, other.surname);
    if (res == 0)
        return strcmp(name, other.name) < 0;
    return res < 0;
}

// Output operator
std::ostream& operator<<(std::ostream& out, const NOTE& note) {
    out << "Surname: " << (note.surname ? note.surname : "-") << ", ";
    out << "Name: " << (note.name ? note.name : "-") << ", ";
    out << "Phone: " << (note.phone ? note.phone : "-") << ", ";
    out << "Birthday: " << note.birthday[0] << "." << note.birthday[1] << "." << note.birthday[2];
    return out;
}

// Input operator
std::istream& operator>>(std::istream& in, NOTE& note) {
    char buffer[256];
    int day, month, year;

    std::cout << "Enter surname: ";
    in >> buffer;
    note.setSurname(buffer);

    std::cout << "Enter name: ";
    in >> buffer;
    note.setName(buffer);

    std::cout << "Enter phone: ";
    in >> buffer;
    note.setPhone(buffer);

    std::cout << "Enter birthday (day month year): ";
    in >> day >> month >> year;
    note.setBirthday(day, month, year);

    return in;
}

