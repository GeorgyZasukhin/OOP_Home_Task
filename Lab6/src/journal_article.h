#pragma once

#include "publication.h"

class JournalArticle final : public Publication
{
public:
    JournalArticle(std::string doi, std::string title, std::string author,
                   int year, SheetCount volume, int issueNumber);

    // Зберігає доступ до describe(int), оголошеного в базовому класі.
    using Publication::describe;
    std::string describe() const;
    int getIssueNumber() const noexcept;

private:
    int issueNumber_;
};
