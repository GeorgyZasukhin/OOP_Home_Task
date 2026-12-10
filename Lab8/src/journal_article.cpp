#include "journal_article.h"

#include <algorithm>
#include <ostream>
#include <stdexcept>
#include <utility>

JournalArticle::JournalArticle(
    std::string doi, std::string title, std::string author, int year,
    int issueNumber, SheetCount textVolume, SheetCount appendixVolume,
    std::vector<std::string> coauthors)
    : Publication(std::move(doi), std::move(title), std::move(author), year),
      issueNumber_(issueNumber), textVolume_(textVolume),
      appendixVolume_(appendixVolume), coauthors_(std::move(coauthors))
{
    if (issueNumber_ < 1 || textVolume_ < SheetCount{}
        || appendixVolume_ < SheetCount{})
    {
        throw std::invalid_argument("Invalid journal issue or volume");
    }
    if (!std::all_of(coauthors_.begin(), coauthors_.end(), hasText))
    {
        throw std::invalid_argument("Coauthor names must contain text");
    }

    // Перевіряємо, що сума обсягів уміщується в SheetCount.
    static_cast<void>(textVolume_ + appendixVolume_);
}

int JournalArticle::getIssueNumber() const noexcept
{
    return issueNumber_;
}

std::string JournalArticle::describe() const
{
    return getDoi() + " | Journal #" + std::to_string(issueNumber_) + ": "
        + getTitle() + " (" + getAuthor() + ", " + std::to_string(getYear())
        + ")";
}

SheetCount JournalArticle::getVolume() const
{
    return textVolume_ + appendixVolume_;
}

std::size_t JournalArticle::getCoauthorCount() const noexcept
{
    return coauthors_.size();
}

JournalArticle* JournalArticle::clone() const
{
    return new JournalArticle(*this);
}

std::ostream& operator<<(std::ostream& out, const JournalArticle& article)
{
    return out << article.describe();
}
