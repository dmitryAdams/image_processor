#include "ImageProcessor.h"

int main(int argc, char **argv) {

    std::unique_ptr<ImageProcessor> processor;
    try {
        processor = std::make_unique<ImageProcessor>(argc, argv);
    } catch (args_parser_exceptions::AbstractArgsParserException &e) {
        std::cout << e.what() << '\n';
        return 0;
    } catch (InfoException &) {
        // ImageProcessor was called without args, information about utility, but don't continue program
        return 0;
    }
    try {
        processor->ReadInput();
    } catch (bmp_manager_exceptions::AbstractBMPManagerException &e) {
        std::cout << e.what() << '\n';
        return 0;
    }
    processor->ApplyFilters();
    try {
        processor->WriteOutput();
    } catch (bmp_manager_exceptions::AbstractBMPManagerException &e) {
        std::cout << e.what() << '\n';
        return 0;
    }
}
