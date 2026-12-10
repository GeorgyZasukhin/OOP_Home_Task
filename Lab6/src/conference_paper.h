#pragma once

#include "publication.h"

class ConferencePaper final : public Publication
{
public:
    ConferencePaper(std::string doi, std::string title, std::string author,
                    int year, SheetCount volume, std::string venue);

    const std::string& getVenue() const noexcept;
    bool takesPlaceIn(const std::string& venue) const noexcept;

private:
    std::string venue_;
};
