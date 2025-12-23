//
// Created by adams on 21.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_IMAGEPROCESSOR_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_IMAGEPROCESSOR_H_
#include <iostream>
#include "ArgsParser.h"
#include "BMPManager.h"
#include "Filters.h"
class InfoException : public std::exception {};
class ImageProcessor {
public:
    ImageProcessor(int argc, char **argv);
    void ReadCommand(int argc, char **argv);
    void ReadInput();
    void ApplyFilters();
    void WriteOutput();
    ~ImageProcessor() = default;

private:
    void Info(std::ostream &out);
    std::string input_;
    std::string output_;
    std::vector<std::unique_ptr<AbstractFilter>> filters_;
    std::unique_ptr<BMPManager> manager_;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_IMAGEPROCESSOR_H_
