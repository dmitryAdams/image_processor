#include <exception>
#include <string>
namespace bmp_manager_exceptions {

class AbstractBMPManagerException : public std::exception {
public:
    ~AbstractBMPManagerException() override = default;
};

class FileNotFoundException : public AbstractBMPManagerException {
public:
    explicit FileNotFoundException(const std::string &path) {
        message_ = "File with path : " + path + "doesn't exist";
    }
    const char *what() const noexcept override {
        return message_.c_str();
    }
    ~FileNotFoundException() override = default;

private:
    std::string message_;
};
class ToShortFileException : public AbstractBMPManagerException {
public:
    ToShortFileException(const std::string &input, const std::string &reading_part) {
        message_ = "Input" + input + "too short to read" + reading_part;
    }
    const char *what() const noexcept override {
        return message_.c_str();
    }
    ~ToShortFileException() override = default;

private:
    std::string message_;
};
class AnyBitmapMissingException : public AbstractBMPManagerException {
public:
    const char *what() const noexcept override {
        return "BMPManager has no any Bitmap";
    }
    ~AnyBitmapMissingException() override = default;
};
class WriteIntoFileException : public AbstractBMPManagerException {
public:
    WriteIntoFileException(const std::string &output, const std::string &writing_part) {
        message_ = "Something went wrong while trying to write" + writing_part + "into" + output +
                   "\n maybe you have no enough space on your disk";
    }
    const char *what() const noexcept override {
        return message_.c_str();
    }
    ~WriteIntoFileException() override = default;

private:
    std::string message_;
};
}  // namespace bmp_manager_exceptions
