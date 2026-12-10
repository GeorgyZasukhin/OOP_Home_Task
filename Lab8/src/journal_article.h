#pragma once

#include "publication.h"

#include <vector>

class JournalArticle final : public Publication
{
public:
    JournalArticle(std::string doi, std::string title, std::string author,
                   int year, int issueNumber, SheetCount textVolume,
                   SheetCount appendixVolume, std::vector<std::string> coauthors);

    int getIssueNumber() const noexcept;
    std::string describe() const override;
    SheetCount getVolume() const override;
    std::size_t getCoauthorCount() const noexcept override;

    // Коваріантне повернення зберігає конкретний тип копії.
    [[nodiscard]] JournalArticle* clone() const override;

private:
    int issueNumber_;
    SheetCount textVolume_;
    SheetCount appendixVolume_;
    std::vector<std::string> coauthors_;
};

std::ostream& operator<<(std::ostream& out, const JournalArticle& article);
