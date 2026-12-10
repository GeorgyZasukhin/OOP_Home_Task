#include "sheet_count.h"

#include <charconv>
#include <istream>
#include <ostream>
#include <string>

std::ostream& operator<<(std::ostream& out, SheetCount count)
{
    // Формуємо рядок окремо, щоб зберегти параметри потоку.
    const std::int64_t value = count.getHundredths();
    const auto magnitude = value < 0 ? -value : value;
    std::string digits = std::to_string(magnitude);
    if (digits.size() < 3)
    {
        digits.insert(0, 3 - digits.size(), '0');
    }
    digits.insert(digits.size() - 2, 1, '.');
    if (value < 0)
    {
        digits.insert(0, 1, '-');
    }
    return out << digits;
}

std::istream& operator>>(std::istream& in, SheetCount& count)
{
    // Читаємо точне десяткове число з двома знаками після крапки.
    std::string token;
    if (!(in >> token))
    {
        return in;
    }
    const auto dot = token.find('.');
    const auto start = token.front() == '-' ? 1U : 0U;
    if (dot == std::string::npos || dot <= start || token.size() - dot != 3)
    {
        in.setstate(std::ios::failbit);
        return in;
    }
    token.erase(dot, 1);
    std::int32_t hundredths = 0;
    const auto end = token.data() + token.size();
    const auto parsed = std::from_chars(token.data(), end, hundredths);
    if (parsed.ec != std::errc{} || parsed.ptr != end)
    {
        in.setstate(std::ios::failbit);
        return in;
    }
    count = SheetCount{hundredths};
    return in;
}
