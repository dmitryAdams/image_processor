//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_ARGSPARSER_ARGSPARSER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_ARGSPARSER_ARGSPARSER_H_
#include <string>
#include <vector>
#include <optional>
#include <stdexcept>
#include <iostream>
#include "ArgsParserVars.h"
#include "ArgsParserException.cpp"
#include <any>

struct FilterArgs {
    FilterType filter_name;
    std::vector<std::any> args;
};
struct RenderedCommand {
    std::string input;
    std::string output;
    std::vector<FilterArgs> filters;
};

class ArgsReader {
public:
    ArgsReader(int argc, char **argv);
    std::string GetNextWord();
    bool EndOfArgs();

private:
    size_t current_word_;
    std::vector<std::string> words_;
};

FilterType FlagIntoFilter(const std::string &flag);

RenderedCommand ArgsParser(int argc, char **argv);

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_ARGSPARSER_ARGSPARSER_H_
