#pragma once

#include "publication.h"

#include <cstdint>

class ConferencePaper final : public Publication
{
public:
    ConferencePaper(std::string doi, std::string title, std::string author,
                    int year, std::string venue, std::int32_t characterCount,
                    std::size_t authorCount);

    const std::string& getVenue() const noexcept;
    bool takesPlaceIn(const std::string& venue) const noexcept;
    std::string describe() const override;
    SheetCount getVolume() const override;
    std::size_t getCoauthorCount() const noexcept override;
    [[nodiscard]] ConferencePaper* clone() const override;

private:
    std::string venue_;
    std::int32_t characterCount_;
    std::size_t authorCount_;
};
