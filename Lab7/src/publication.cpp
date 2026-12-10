#include "publication.h"

#include <ostream>
#include <stdexcept>
#include <utility>

Publication::Publication(std::string doi, std::string title, std::string author,
                         int year)
    : doi_(std::move(doi)), title_(std::move(title)),
      author_(std::move(author)), year_(year)
{
    if (!hasText(doi_) || !hasText(title_) || !hasText(author_)
        || year_ < 1 || year_ > 9999)
    {
        throw std::invalid_argument("Invalid publication fields");
    }
}

bool Publication::hasText(const std::string& text) noexcept
{
    return text.find_first_not_of(" \t\n\r\f\v") != std::string::npos;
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

std::unique_ptr<Publication> Publication::cloneOwned() const
{
    return std::unique_ptr<Publication>{clone()};
}

void printPublication(const Publication& publication, std::ostream& out)
{
    out << publication.describe() << " | " << publication.getVolume()
        << " author sheets | coauthors: " << publication.getCoauthorCount()
        << '\n';
}
