#include "preprint.h"

#include <stdexcept>
#include <utility>

Preprint::Preprint(std::string doi, std::string title, std::string author,
                   int year, SheetCount volume, std::string repository,
                   int revision)
    : Publication(std::move(doi), std::move(title), std::move(author),
                  year, volume), repository_(std::move(repository)),
      revision_(revision)
{
    if (repository_.find_first_not_of(" \t\n\r\f\v") == std::string::npos
        || revision_ < 1)
    {
        throw std::invalid_argument("Invalid preprint repository or revision");
    }
}

const std::string& Preprint::getRepository() const noexcept
{
    return repository_;
}

std::string Preprint::getVersionLabel() const
{
    return repository_ + " v" + std::to_string(revision_);
}
