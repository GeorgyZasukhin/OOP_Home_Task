#pragma once

#include "sheet_count.h"

#include <iosfwd>
#include <string>

class Publication
{
public:
    virtual ~Publication() = default;

    const std::string& getDoi() const noexcept;
    const std::string& getTitle() const noexcept;
    const std::string& getAuthor() const noexcept;
    int getYear() const noexcept;
    SheetCount getVolume() const noexcept;

    std::string describe() const;
    std::string describe(int width) const;

protected:
    // Спільні поля заповнюють конструктори похідних публікацій.
    Publication(std::string doi, std::string title, std::string author,
                int year, SheetCount volume);
    Publication(const Publication&) = default;
    Publication& operator=(const Publication&) = default;

private:
    std::string doi_;
    std::string title_;
    std::string author_;
    int year_;
    SheetCount volume_;
};

void printCard(const Publication& publication, std::ostream& out);
