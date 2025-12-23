//
// Created by adams on 21.10.2025.
//

#include "ImageProcessor.h"
void ImageProcessor::Info(std::ostream &out = std::cout) {
    out << "image_processor - a utility for applying graphical filters to BMP images (24-bit,"
           " uncompressed).\n"
           "\n"
           "Usage:\n"
           "image_processor {Input File Path} {Output File Path}\n"
           "[-{filter name 1} [filter parameter 1] [filter parameter 2] ...]\n"
           "[-{filter name 2} [filter parameter 1] [filter parameter 2] ...] ..."
           "Example:\n"
           "`./image_processor input.bmp /tmp/output.bmp -crop 800 600 -gs -blur 0.5`\n"
           "\n"
           "In this example\n"
           "1. Load image from file `input.bmp`\n"
           "2. Crops it from the left top corner with size 800х600 pixels\n"
           "3. Converts it to grayscale\n"
           "4. Make Gaussian blur with sigma = 0.5\n"
           "5. Save the result into file /tmp/output.bmp"
           "\n"
           "Filters are applied sequentially in the order they are listed.\n"
           "If no filters are specified, the image is saved unchanged.\n"
           "\n"
           "List of filters:\n"
           "\n"
           "-crop <width> <height>\n"
           "  Crops the image to the specified width and height, starting from the top-left corner.\n"
           "\n"
           "-gs\n"
           "  Converts the image to grayscale using the formula\n"
           "\n"
           "-neg\n"
           " converts the image into a negative\n"
           "\n"
           "-sharp\n"
           "  Sharpens the image.\n"
           "\n"
           "-edge <threshold>\n"
           "  0 <= <threshold> <= 1"
           "  Detecting edges\n"
           "\n"
           "-blur <sigma>\n"
           "  0 <= <sigma>"
           "  Applies Gaussian blur with the specified sigma value.\n"
           "Custom filter:\n"
           "-carving <iterations>\n"
           "  It makes seam carving algorithm, which compresses photo by removing the least meaningful pixels\n"
           "  <iterations> - count of iterations which algorithm will made every iteration delete one vertical "
           "  line\n"
           "  of the least meaningful pixels\n"
           "\n"
           "Examples:\n"
           "image_processor photo.bmp result.bmp -neg\n"
           "image_processor in.bmp out.bmp -crop 400 300 -sharp\n"
           "image_processor in.bmp out.bmp -gs -blur 1.0 -edge 0.2\n"
           "\n"
           "If you run program with wrong parametrs, you will get some explanation, where you were wrong and\n"
           "what to change\n";
}
void ImageProcessor::ReadCommand(int argc, char **argv) {
    auto [input, output, filters_signature] = ArgsParser(argc, argv);
    input_.swap(input);
    output_.swap(output);
    filters_.resize(filters_signature.size());
    for (size_t i = 0; i < filters_signature.size(); ++i) {
        const auto &[filter_type, args] = filters_signature[i];
        auto &filter = filters_[i];
        switch (filter_type) {
            case FilterType::Crop:
                filter = std::make_unique<CropFilter>(std::any_cast<size_t>(args[1]), std::any_cast<size_t>(args[0]));
                break;
            case FilterType::GaussianBlur:
                filter = std::make_unique<GaussianBlurFilter>(std::any_cast<double>(args[0]));
                break;
            case FilterType::Grayscale:
                filter = std::make_unique<GrayScaleFilter>();
                break;
            case FilterType::EdgeDetection:
                filter = std::make_unique<EdgeDetectionFilter>(std::any_cast<double>(args[0]));
                break;
            case FilterType::Negative:
                filter = std::make_unique<NegativeFilter>();
                break;
            case FilterType::Sharpening:
                filter = std::make_unique<SharpeningFilter>();
                break;
            case FilterType::SeamCarving:
                filter = std::make_unique<SeamCarvingFilter>(std::any_cast<size_t>(args[0]));
                break;
            default:
                // dev branch
                throw std::logic_error(
                    "DEVELOPER INFO:There is no connected filter with this type, programmer! add another one case");
        }
    }
}

void ImageProcessor::ReadInput() {
    manager_->Read(input_);
}
void ImageProcessor::ApplyFilters() {
    for (auto &filter : filters_) {
        manager_->Store(filter->operator()(manager_->Get()));
    }
}
void ImageProcessor::WriteOutput() {
    manager_->Write(output_);
}
ImageProcessor::ImageProcessor(int argc, char **argv) : manager_(std::make_unique<BMPManager>()) {
    if (argc == 1) {
        Info();
        throw InfoException();
    } else {
        ReadCommand(argc, argv);
    }
}
