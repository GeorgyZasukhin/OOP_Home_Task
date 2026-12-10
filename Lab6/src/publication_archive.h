#pragma once

#include "publication.h"

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

class PublicationArchive
{
public:
    void add(std::unique_ptr<Publication> publication);
    std::size_t size() const noexcept;
    const Publication& at(std::size_t index) const;
    std::vector<std::reference_wrapper<const Publication>> findByYear(
        int year) const;

private:
    std::vector<std::unique_ptr<Publication>> publications_;
};
