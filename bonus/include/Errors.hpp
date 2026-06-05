/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Errors
*/

#ifndef ERRORS_HPP
#define ERRORS_HPP

class Error : public std::exception {
    private:
        std::string _msg;
    public:
        Error(const std::string &msg) : _msg(msg) {}
        const char *what() const noexcept override { return _msg.c_str(); }
};

class ParsingError : public Error {
    public:
        ParsingError(const std::string &msg)
            : Error("Parsing error: " + msg) {}
};

class WrittingError : public Error {
    public:
        WrittingError(const std::string &msg)
            : Error("Writting error: " + msg) {}
};

#endif /* ERRORS_HPP */