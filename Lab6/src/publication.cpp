#include "publication.h"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace
{
    bool hasText(const std::string& text)
    {
        return text.find_first_not_of(" \t\n\r\f\v") != std::string::npos;
    }
}

Publication::Publication(std::string doi, std::string title, std::string author,
                         int year, SheetCount volume)
    : doi_(std::move(doi)), title_(std::move(title)),
      author_(std::move(author)), year_(year), volume_(volume)
{
    if (!hasText(doi_) || !hasText(title_) || !hasText(author_)
        || year_ < 1 || year_ > 9999 || volume_ < SheetCount{})
    {
        throw std::invalid_argument("Invalid publication fields");
    }
}

const std::string& Publication::getDoi() const noexcept
{
    return doi_;
}

const std::string& Publication::getTitle() const noexcept
{
    return title_;
}

const std::string& Publication::getAuthor() const noexcept
{
    return author_;
}

int Publication::getYear() const noexcept
{
    return year_;
}

SheetCount Publication::getVolume() const noexcept
{
    return volume_;
}

std::string Publication::describe() const
{
    return title_ + " (" + std::to_string(year_) + ")";
}

std::string Publication::describe(int width) const
{
    std::ostringstream line;
    line << std::left << std::setw(width) << doi_ << " | " << describe();
    return line.str();
}

void printCard(const Publication& publication, std::ostream& out)
{
    out << publication.getDoi() << " | " << publication.getTitle()
        << " | " << publication.getAuthor() << " | "
        << publication.getYear() << " | " << publication.getVolume()
        << " author sheets\n";
}
