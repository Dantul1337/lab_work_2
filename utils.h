#pragma once

#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

class redirect_output_wrapper
{
private:
    std::ostream &stream_;
    std::streambuf *oldBuffer_;

public:
    explicit redirect_output_wrapper(std::ostream &stream)
        : stream_(stream), oldBuffer_(stream.rdbuf()) {}

    redirect_output_wrapper(const redirect_output_wrapper &) = delete;
    redirect_output_wrapper &operator=(const redirect_output_wrapper &) = delete;

    ~redirect_output_wrapper() { stream_.rdbuf(oldBuffer_); }
    void redirect(std::ostream &destination) { stream_.rdbuf(destination.rdbuf()); }
};

inline std::string readLine(const std::string &prompt)
{
    std::cout << prompt;
    std::string value;
    if (!std::getline(std::cin, value))
        throw std::runtime_error("Ввод завершён. Программа будет закрыта.");

    std::cerr << "[Ввод] " << prompt << value << '\n';
    return value;
}

template <typename T>
inline T readNumber(const std::string &prompt, T minValue, T maxValue)
{
    while (true)
    {
        const std::string line = readLine(prompt);
        std::istringstream input(line);
        T value{};
        std::string extra;

        if ((input >> value) && !(input >> extra) &&
            value >= minValue && value <= maxValue)
            return value;

        std::cout << "Некорректный ввод. Допустимый диапазон: "
                  << minValue << " - " << maxValue << ".\n";
        std::cerr << "[Ошибка ввода] Ожидалось значение от "
                  << minValue << " до " << maxValue << ".\n";
    }
}

inline int readId(const std::string &prompt)
{
    return readNumber<int>(prompt, 0, std::numeric_limits<int>::max());
}

inline std::string readNonEmptyString(const std::string &prompt)
{
    while (true)
    {
        std::string value = readLine(prompt);
        const std::size_t first = value.find_first_not_of(" \t\r\n");
        if (first != std::string::npos)
        {
            const std::size_t last = value.find_last_not_of(" \t\r\n");
            return value.substr(first, last - first + 1);
        }
        std::cout << "Строка не должна быть пустой.\n";
        std::cerr << "[Ошибка ввода] Получена пустая строка.\n";
    }
}

inline bool readBool(const std::string &prompt)
{
    return readNumber<int>(prompt + " (1 - да, 0 - нет): ", 0, 1) == 1;
}

inline void logAction(const std::string &message)
{
    std::cerr << "[Действие] " << message << '\n';
}
