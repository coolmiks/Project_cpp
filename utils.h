#ifndef UTILS_H
#define UTILS_H

#include <string>

int getValidatedInt(const std::string& prompt);
int getPositiveInt(const std::string& prompt);
std::string getFilename(const std::string& prompt);
bool getYesNoDecision(const std::string& prompt);

#endif