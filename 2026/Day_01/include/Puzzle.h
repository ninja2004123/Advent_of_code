#pragma once

#include <string>
#include <vector>

// Returns the file's lines. Throws std::runtime_error if it cannot be opened.
std::vector<std::string> readLines(const std::string &path);
