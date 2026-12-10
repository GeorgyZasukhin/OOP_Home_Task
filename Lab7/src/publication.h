#pragma once

#include "sheet_count.h"

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>

class Publication
{
public:
    virtual ~Publication() = default;

    const std::string& getDoi() const noexcept;
    const std::string& getTitle() const noexcept;
    const std::string& getAuthor() const noexcept;
    int getYear() const noexcept;

    // Конкретна публікація визначає опис, обсяг і кількість співавторів.
    virtual std::string describe() const = 0;
    virtual SheetCount getVolume() const = 0;
    virtual std::size_t getCoauthorCount() const noexcept = 0;

    // Вказівник від clone() передає володіння копією викликачу.
    [[nodiscard]] virtual Publication* clone() const = 0;
    [[nodiscard]] std::unique_ptr<Publication> cloneOwned() const;

protected:
    Publication(std::string doi, std::string title, std::string author, int year);
    Publication(const Publication&) = default;
    Publication& operator=(const Publication&) = default;
    static bool hasText(const std::string& text) noexcept;

private:
    std::string doi_;
    std::string title_;
    std::string author_;
    int year_;
};

void printPublication(const Publication& publication, std::ostream& out);
