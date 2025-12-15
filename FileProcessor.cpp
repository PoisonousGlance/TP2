#define _CRT_SECURE_NO_WARNINGS
#include "FileProcessor.h"
#include "Exceptions.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

FileProcessor::FileProcessor() {
    std::cout << "FileProcessor: constructor called" << std::endl;
}

FileProcessor::~FileProcessor() {
    std::cout << "FileProcessor: destructor called" << std::endl;
}

static bool isVowel(char c) {
    c = static_cast<char>(tolower(c));
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y';
}

void FileProcessor::processFile(const char* filename) {
    std::ifstream fin(filename);
    if (!fin)
        throw FileException("Cannot open input file");

    std::stringstream buffer;
    buffer << fin.rdbuf();
    fin.close();

    std::string text = buffer.str();
    bool newWord = true;

    for (size_t i = 0; i < text.length(); ++i) {
        if (std::isalpha(static_cast<unsigned char>(text[i]))) {
            if (newWord && isVowel(text[i])) {
                text[i] = static_cast<char>(toupper(text[i]));
            }
            newWord = false;
        }
        else {
            newWord = true;
        }
    }

    std::cout << "Processed text:\n";
    std::cout << text << std::endl;
}
