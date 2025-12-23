#include "ArgsParser.h"
FilterType FlagIntoFilter(const std::string &flag) {
    if (TYPE_BY_FLAG.find(flag) != TYPE_BY_FLAG.end()) {
        return TYPE_BY_FLAG.find(flag)->second;
    } else {
        if (!flag.empty() && flag[0] == '-') {
            throw args_parser_exceptions::WrongFlagException(flag);
        } else {
            throw args_parser_exceptions::NotFlagException(flag);
        }
    }
}
RenderedCommand ArgsParser(int argc, char **argv) {
    ArgsReader reader(argc, argv);
    RenderedCommand command;
    if (reader.EndOfArgs()) {
        return command;
    }
    command.input = reader.GetNextWord();
    command.output = reader.GetNextWord();
    while (!reader.EndOfArgs()) {
        FilterArgs cur;
        cur.filter_name = FlagIntoFilter(reader.GetNextWord());
        switch (cur.filter_name) {
            case FilterType::Crop:
                try {
                    cur.args.push_back(static_cast<size_t>(std::stoull(reader.GetNextWord())));
                } catch (std::invalid_argument &e) {
                    throw args_parser_exceptions::WrongTypeOfArgumentException(
                        "-crop [integer type greater than 0] [integer type greater than 0]",
                        "-crop [not a integer greater than 0] [*]");
                }
                try {
                    cur.args.push_back(static_cast<size_t>(std::stoull(reader.GetNextWord())));
                } catch (std::invalid_argument &e) {
                    throw args_parser_exceptions::WrongTypeOfArgumentException(
                        "-crop [integer type greater than 0] [integer type greater than 0]",
                        "-crop [integer type greater than 0] [not a integer greater than 0]");
                }
                break;
            case FilterType::GaussianBlur:
                try {
                    auto element = std::stod(reader.GetNextWord());
                    if (element < 0) {
                        throw args_parser_exceptions::WrongTypeOfArgumentException("-blur [float type >= than 0]",
                                                                                   "-blur [float type < than 0");
                    }
                    cur.args.push_back(element);
                } catch (std::invalid_argument &e) {
                    throw args_parser_exceptions::WrongTypeOfArgumentException("-blur [float type]",
                                                                               "-blur [not a float type]");
                }
                break;
            case FilterType::Sharpening:
                break;
            case FilterType::Negative:
                break;
            case FilterType::Grayscale:
                break;
            case FilterType::EdgeDetection:
                try {
                    auto element = std::stod(reader.GetNextWord());
                    if (element < 0 || element > 1) {
                        throw args_parser_exceptions::WrongTypeOfArgumentException(
                            "-edge [float type >= than 0 and <= 1]", "-edge [float type < than 0]");
                    }
                    cur.args.push_back(element);
                } catch (std::invalid_argument &e) {
                    throw args_parser_exceptions::WrongTypeOfArgumentException("-blur [float type]",
                                                                               "-blur [not a float type]");
                }
                break;
            case FilterType::SeamCarving:
                try {
                    cur.args.push_back(static_cast<size_t>(std::stoull(reader.GetNextWord())));
                } catch (std::invalid_argument &e) {
                    throw args_parser_exceptions::WrongTypeOfArgumentException("-carving [integer type greater than 0]",
                                                                               "-crop [not a integer greater than 0]");
                }
                break;
            default:
                throw std::logic_error("DEVELOPER INFO: THERE IS NO BEHAVIOR TO this FilterType");
        }
        command.filters.push_back(cur);
    }
    return command;
}
ArgsReader::ArgsReader(int argc, char **argv) : current_word_(0) {
    words_.resize(argc);
    for (int i = 0; i < argc; ++i) {
        words_[i] = std::string(argv[i]);
    }
    words_.erase(words_.begin());
}
std::string ArgsReader::GetNextWord() {
    if (current_word_ < words_.size()) {
        return words_[current_word_++];
    } else {
        throw args_parser_exceptions::MissingArgumentsException();
    }
}
bool ArgsReader::EndOfArgs() {
    return current_word_ >= words_.size();
}
