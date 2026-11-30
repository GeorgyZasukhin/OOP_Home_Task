#include "article.h"

#include <stdexcept>
#include <tuple>
#include <utility>

namespace
{
    auto key(const Article& article) noexcept
    {
        return std::tie(article.getAuthor(), article.getTitle(), article.getDoi());
    }

    bool hasText(const std::string& text)
    {
        return text.find_first_not_of(" \t\n\r\f\v") != std::string::npos;
    }
}

Article::Article(std::string doi, std::string title, std::string author,
                 int year, SheetCount volume)
    : doi_(std::move(doi)), title_(std::move(title)),
      author_(std::move(author)), year_(year), volume_(volume)
{
    if (!hasText(doi_) || !hasText(title_) || !hasText(author_)
        || year_ < 1 || year_ > 9999 || volume_ < SheetCount{})
    {
        throw std::invalid_argument("Invalid article fields");
    }
}

const std::string& Article::getDoi() const noexcept
{
    return doi_;
}

const std::string& Article::getTitle() const noexcept
{
    return title_;
}

const std::string& Article::getAuthor() const noexcept
{
    return author_;
}

int Article::getYear() const noexcept
{
    return year_;
}

SheetCount Article::getVolume() const noexcept
{
    return volume_;
}

bool Article::sameContent(const Article& other) const noexcept
{
    return *this == other && year_ == other.year_ && volume_ == other.volume_;
}

bool operator==(const Article& first, const Article& second) noexcept
{
    return key(first) == key(second);
}

bool operator!=(const Article& first, const Article& second) noexcept
{
    return !(first == second);
}

bool operator<(const Article& first, const Article& second) noexcept
{
    return key(first) < key(second);
}
