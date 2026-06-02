#ifndef FILE_HELPER_H
#define FILE_HELPER_H

#include <string>

bool generateAndSaveData(const std::string& filename, int size);
int* readDataFromFile(const std::string& filename, int& outSize);
bool saveResultToFile(const std::string& filename, int result);

#endif