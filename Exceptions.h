#define _CRT_SECURE_NO_WARNINGS
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <cstring>

class BaseException : public std::exception {
protected:
    char* message;
public:
    BaseException(const char* msg) {
        message = new char[strlen(msg) + 1];
        strcpy(message, msg);
    }
    BaseException(const BaseException& other) {
        message = new char[strlen(other.message) + 1];
        strcpy(message, other.message);
    }
    BaseException& operator=(const BaseException& other) {
        if (this != &other) {
            delete[] message;
            message = new char[strlen(other.message) + 1];
            strcpy(message, other.message);
        }
        return *this;
    }
    virtual ~BaseException() noexcept {
        delete[] message;
    }
    const char* what() const noexcept override {
        return message;
    }
};

class IndexException : public BaseException {
public:
    IndexException(const char* msg) : BaseException(msg) {}
};

class DateException : public BaseException {
public:
    DateException(const char* msg) : BaseException(msg) {}
};

class FileException : public BaseException {
public:
    FileException(const char* msg) : BaseException(msg) {}
};

#endif
