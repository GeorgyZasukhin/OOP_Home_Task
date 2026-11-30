#include "article.h"
#include "sheet_count.h"

#include <charconv>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
    bool readQuoted(std::istream& in, std::string& text)
    {
        in >> std::ws;
        return in.peek() == '"' && static_cast<bool>(in >> std::quoted(text));
    }
}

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

std::ostream& operator<<(std::ostream& out, const Article& article)
{
    // Лапки й зворотні скісні риски екранує std::quoted.
    std::ostringstream row;
    row << std::quoted(article.getDoi()) << ' ' << std::quoted(article.getTitle())
        << ' ' << std::quoted(article.getAuthor()) << ' '
        << std::to_string(article.getYear()) << ' ' << article.getVolume();
    return out << row.str();
}

std::istream& operator>>(std::istream& in, Article& article)
{
    std::string doi, title, author, yearText;
    SheetCount volume;
    if (!readQuoted(in, doi) || !readQuoted(in, title)
        || !readQuoted(in, author) || !(in >> yearText >> volume))
    {
        in.setstate(std::ios::failbit);
        return in;
    }
    int year = 0;
    const auto end = yearText.data() + yearText.size();
    const auto parsed = std::from_chars(yearText.data(), end, year);
    if (parsed.ec != std::errc{} || parsed.ptr != end)
    {
        in.setstate(std::ios::failbit);
        return in;
    }
    try
    {
        // Публікуємо новий запис після читання й перевірки всіх полів.
        article = Article{std::move(doi), std::move(title),
                          std::move(author), year, volume};
    }
    catch (const std::invalid_argument&)
    {
        in.setstate(std::ios::failbit);
    }
    return in;
}
