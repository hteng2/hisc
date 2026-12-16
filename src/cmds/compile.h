#ifndef compile_h
#define compile_h

#include <expected>
#include <string>
#include <vector>

std::expected<void, std::vector<std::string>> compile(std::string in_file,
                                                      std::string out_file);

#endif
