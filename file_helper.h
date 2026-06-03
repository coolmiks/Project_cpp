#ifndef FILE_HELPER_H
#define FILE_HELPER_H

#include <string>

bool fileExists(const std::string& filename);
bool generateAndSaveData(const std::string& filename, int size);
bool manualInputAndSaveData(const std::string& filename, int size);

std::string getFileContentForPreview(const std::string& filename);

int* readDataFromFile(const std::string& filename, int& outSize);
bool saveResultToFile(const std::string& filename, int result);

#endif