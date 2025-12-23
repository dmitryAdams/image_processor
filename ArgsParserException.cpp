#include <stdexcept>
#include "ArgsParserVars.h"

namespace args_parser_exceptions {
class AbstractArgsParserException : public std::exception {
public:
    const char *what() const noexcept override {
        return message_.c_str();
    }
    ~AbstractArgsParserException() override = default;

protected:
    std::string message_;
};

class WrongFlagException : public AbstractArgsParserException {
public:
    explicit WrongFlagException(const std::string &flag) {
        message_ = "one of the following flags was expected:\n";
        for (const auto &[key, value] : FLAG_BY_TYPE) {
            message_ += value + "\n";
        }
        message_ += "but was provided: " + flag;
    }
    ~WrongFlagException() override = default;
};

class NotFlagException : public AbstractArgsParserException {
public:
    explicit NotFlagException(const std::string &arg) {
        message_ = "one of the following flags was expected:\n";
        for (const auto &[key, value] : FLAG_BY_TYPE) {
            message_ += value + "\n";
        }
        message_ += "but not flag was provided: " + arg;
    }
    ~NotFlagException() override = default;
};

class MissingArgumentsException : public AbstractArgsParserException {
public:
    explicit MissingArgumentsException() {
        message_ =
            "Too few arguments to run this command"
            "Most likely, your last flag missing some arguments";
    }
    ~MissingArgumentsException() override = default;
};
class WrongTypeOfArgumentException : public AbstractArgsParserException {
public:
    explicit WrongTypeOfArgumentException(const std::string &flag_signature, const std::string &cur_signature) {
        message_ =
            "you try to use flag with wrong parameters\n"
            "its signature looks like: " +
            flag_signature + "\n" + "but you try to run it like this: " + cur_signature + "\n";
    }
    ~WrongTypeOfArgumentException() override = default;
};
}  // namespace args_parser_exceptions