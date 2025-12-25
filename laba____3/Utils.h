#pragma once
#include <string>

int ReadInt(const std::string& prompt, int minVal, int maxVal);
bool ReadYesNo(const std::string& prompt);
std::string ReadString(const std::string& prompt);
