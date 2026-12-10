#include "journal_article.h"

#include <stdexcept>
#include <utility>

JournalArticle::JournalArticle(std::string doi, std::string title,
                               std::string author, int year, SheetCount volume,
                               int issueNumber)
    // Спершу ініціалізується Publication, потім номер випуску.
    : Publication(std::move(doi), std::move(title), std::move(author),
                  year, volume), issueNumber_(issueNumber)
{
    if (issueNumber_ < 1)
    {
        throw std::invalid_argument("Issue number must be positive");
    }
}

std::string JournalArticle::describe() const
{
    return Publication::describe() + ", journal issue "
        + std::to_string(issueNumber_);
}

int JournalArticle::getIssueNumber() const noexcept
{
    return issueNumber_;
}
