#include "preprint.h"

#include <stdexcept>
#include <utility>

Preprint::Preprint(std::string doi, std::string title, std::string author,
                   int year, SheetCount volume, std::string repository,
                   int revision, std::size_t coauthorCount)
    : Publication(std::move(doi), std::move(title), std::move(author), year),
      volume_(volume), repository_(std::move(repository)), revision_(revision),
      coauthorCount_(coauthorCount)
{
    if (volume_ < SheetCount{} || !hasText(repository_) || revision_ < 1)
    {
        throw std::invalid_argument("Invalid preprint fields");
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

std::string Preprint::describe() const
{
    return getDoi() + " | Preprint " + getVersionLabel() + ": " + getTitle()
        + " (" + getAuthor() + ", " + std::to_string(getYear()) + ")";
}

SheetCount Preprint::getVolume() const
{
    return volume_;
}

std::size_t Preprint::getCoauthorCount() const noexcept
{
    return coauthorCount_;
}

Preprint* Preprint::clone() const
{
    return new Preprint(*this);
}
