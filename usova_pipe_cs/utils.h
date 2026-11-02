#pragma once
#include <string>

void logAction(const std::string& text);
int getNextId();
void setNextId(int value);
std::string readLine(const std::string& text);
std::string readName(const std::string& text);
int readInt(const std::string& text, int minValue, int maxValue);
double readDouble(const std::string& text);