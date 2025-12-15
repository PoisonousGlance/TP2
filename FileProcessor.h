#define _CRT_SECURE_NO_WARNINGS
#ifndef FILEPROCESSOR_H
#define FILEPROCESSOR_H

class FileProcessor {
public:
    FileProcessor();
    ~FileProcessor();

    void processFile(const char* filename);
};

#endif
