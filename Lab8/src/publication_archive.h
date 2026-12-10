#pragma once

#include "Catalog.h"
#include "publication.h"

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

class PublicationArchive
{
public:
    void add(std::unique_ptr<Publication> publication);
    void clear() noexcept;
    void printCatalog(std::ostream& out) const;
    SheetCount totalVolume() const;
    const Publication* mostCoauthors() const noexcept;
    std::vector<std::string> filterDescriptions(
        const std::function<bool(const Publication&)>& matches) const;
    std::size_t size() const noexcept;
    const Publication& at(std::size_t index) const;
    std::vector<std::reference_wrapper<const Publication>> findByYear(
        int year) const;

private:
    Catalog<std::unique_ptr<Publication>> publications_;
};
