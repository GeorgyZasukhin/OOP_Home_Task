#pragma once

#include "publication.h"

class Preprint final : public Publication
{
public:
    Preprint(std::string doi, std::string title, std::string author,
             int year, SheetCount volume, std::string repository, int revision,
             std::size_t coauthorCount);

    const std::string& getRepository() const noexcept;
    std::string getVersionLabel() const;
    std::string describe() const override;
    SheetCount getVolume() const override;
    std::size_t getCoauthorCount() const noexcept override;
    [[nodiscard]] Preprint* clone() const override;

private:
    SheetCount volume_;
    std::string repository_;
    int revision_;
    std::size_t coauthorCount_;
};
