#include "ArgsParserVars.h"

const std::unordered_map<FilterType, std::string> FLAG_BY_TYPE = {
    {FilterType::Crop, "-crop"},          {FilterType::GaussianBlur, "-blur"}, {FilterType::EdgeDetection, "-edge"},
    {FilterType::Grayscale, "-gs"},       {FilterType::Negative, "-neg"},      {FilterType::Sharpening, "-sharp"},
    {FilterType::SeamCarving, "-carving"}};
const std::unordered_map<std::string, FilterType> TYPE_BY_FLAG = {
    {"-crop", FilterType::Crop},          {"-blur", FilterType::GaussianBlur}, {"-edge", FilterType::EdgeDetection},
    {"-gs", FilterType::Grayscale},       {"-neg", FilterType::Negative},      {"-sharp", FilterType::Sharpening},
    {"-carving", FilterType::SeamCarving}};
