#include "conference_paper.h"

#include <stdexcept>
#include <utility>

ConferencePaper::ConferencePaper(
    std::string doi, std::string title, std::string author, int year,
    std::string venue, std::int32_t characterCount, std::size_t authorCount)
    : Publication(std::move(doi), std::move(title), std::move(author), year),
      venue_(std::move(venue)), characterCount_(characterCount),
      authorCount_(authorCount)
{
    if (!hasText(venue_) || characterCount_ < 0 || authorCount_ == 0)
    {
        throw std::invalid_argument("Invalid conference paper fields");
    }
}

const std::string& ConferencePaper::getVenue() const noexcept
{
    return venue_;
}

bool ConferencePaper::takesPlaceIn(const std::string& venue) const noexcept
{
    return venue_ == venue;
}

std::string ConferencePaper::describe() const
{
    return getDoi() + " | Conference at " + venue_ + ": " + getTitle()
        + " (" + getAuthor() + ", " + std::to_string(getYear()) + ")";
}

SheetCount ConferencePaper::getVolume() const
{
    // 40 000 знаків становлять один авторський аркуш.
    constexpr std::int32_t charactersPerHundredth = 400;
    const auto hundredths = characterCount_ / charactersPerHundredth;
    const auto remainder = characterCount_ % charactersPerHundredth;
    return SheetCount{
        hundredths + (remainder >= charactersPerHundredth / 2 ? 1 : 0)};
}

std::size_t ConferencePaper::getCoauthorCount() const noexcept
{
    return authorCount_ - 1;
}

ConferencePaper* ConferencePaper::clone() const
{
    return new ConferencePaper(*this);
}
