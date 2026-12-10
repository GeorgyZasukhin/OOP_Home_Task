#pragma once

#include "publication.h"

class Preprint final : public Publication
{
public:
    Preprint(std::string doi, std::string title, std::string author,
             int year, SheetCount volume, std::string repository, int revision);

    const std::string& getRepository() const noexcept;
    std::string getVersionLabel() const;

private:
    std::string repository_;
    int revision_;
};
