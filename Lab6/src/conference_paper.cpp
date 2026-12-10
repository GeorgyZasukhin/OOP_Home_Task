#include "conference_paper.h"

#include <stdexcept>
#include <utility>

ConferencePaper::ConferencePaper(std::string doi, std::string title,
                                 std::string author, int year, SheetCount volume,
                                 std::string venue)
    : Publication(std::move(doi), std::move(title), std::move(author),
                  year, volume), venue_(std::move(venue))
{
    if (venue_.find_first_not_of(" \t\n\r\f\v") == std::string::npos)
    {
        throw std::invalid_argument("Conference venue is required");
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
