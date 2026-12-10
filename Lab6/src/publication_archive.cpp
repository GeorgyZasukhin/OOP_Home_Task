#include "publication_archive.h"

#include <stdexcept>
#include <utility>

void PublicationArchive::add(std::unique_ptr<Publication> publication)
{
    if (!publication)
    {
        throw std::invalid_argument("Publication cannot be null");
    }
    publications_.push_back(std::move(publication));
}

std::size_t PublicationArchive::size() const noexcept
{
    return publications_.size();
}

const Publication& PublicationArchive::at(std::size_t index) const
{
    return *publications_.at(index);
}

std::vector<std::reference_wrapper<const Publication>>
PublicationArchive::findByYear(int year) const
{
    std::vector<std::reference_wrapper<const Publication>> matches;
    for (const auto& publication : publications_)
    {
        if (publication->getYear() == year)
        {
            matches.emplace_back(*publication);
        }
    }
    return matches;
}
