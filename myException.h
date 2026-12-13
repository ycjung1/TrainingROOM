#pragma once
#include <exception>
#include <string>

namespace JungYunchae2649114
{
    class myException : public std::exception
    {
        std::string message;
    public:
        myException(const std::string& m = "Exception message"): message{m} {}
        const std::string& getMessage() const { return message; }
    };
}