cmake_minimum_required(VERSION 3.20)
project(image_processor)

set(CMAKE_CXX_STANDARD 20)

add_executable(
    image_processor
    image_processor.cpp
        ArgsParser.cpp
        ArgsParserException.cpp
        ArgsParserVars.cpp
        ArgsParserVars.h
        Bitmap.h
        Bitmap.cpp
        ArgsParser.h
        BMPManager.cpp
        BMPManager.h
        BMPManagerException.cpp
        AbstractFilter.cpp
        AbstractFilter.h
        CropFilter.cpp
        CropFilter.h
        GrayScaleFilter.cpp
        GrayScaleFilter.h
        NegativeFilter.cpp
        NegativeFilter.h
        SharpeningFilter.cpp
        SharpeningFilter.h
        GaussianBlurFilter.cpp
        GaussianBlurFilter.h
        MatrixFilter.cpp
        MatrixFilter.h
        EdgeDetectionFilter.cpp
        EdgeDetectionFilter.h
        Filters.h
        GradientEdgeDetectorFilter.cpp
        GradientEdgeDetectorFilter.h
        SeamCarvingFilter.cpp
        SeamCarvingFilter.h
        ImageProcessor.cpp
        ImageProcessor.h
)
