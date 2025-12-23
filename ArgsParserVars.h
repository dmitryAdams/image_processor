//
// Created by adams on 09.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_ARGSPARSER_ARGSPARSERVARS_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_ARGSPARSER_ARGSPARSERVARS_H_

#include <unordered_map>
#include <string>
#include <vector>

enum FilterType { Crop, Grayscale, Negative, Sharpening, EdgeDetection, GaussianBlur, SeamCarving };
const extern std::unordered_map<FilterType, std::string> FLAG_BY_TYPE;
const extern std::unordered_map<std::string, FilterType> TYPE_BY_FLAG;

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_ARGSPARSER_ARGSPARSERVARS_H_
