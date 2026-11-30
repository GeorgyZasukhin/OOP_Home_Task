#pragma once

#include "sheet_count.h"

#include <iosfwd>
#include <string>

class Article
{
public:
    Article() = default;
    Article(std::string doi, std::string title, std::string author,
            int year, SheetCount volume);

    const std::string& getDoi() const noexcept;
    const std::string& getTitle() const noexcept;
    const std::string& getAuthor() const noexcept;
    int getYear() const noexcept;
    SheetCount getVolume() const noexcept;

    bool sameContent(const Article& other) const noexcept;

private:
    std::string doi_ = "10.0000/draft";
    std::string title_ = "Untitled";
    std::string author_ = "Unknown";
    int year_ = 2000;
    SheetCount volume_;
};

bool operator==(const Article& first, const Article& second) noexcept;
bool operator!=(const Article& first, const Article& second) noexcept;
bool operator<(const Article& first, const Article& second) noexcept;

std::ostream& operator<<(std::ostream& out, const Article& article);
std::istream& operator>>(std::istream& in, Article& article);
