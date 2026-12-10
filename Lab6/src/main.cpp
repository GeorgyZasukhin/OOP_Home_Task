#include "access_request.h"
#include "conference_paper.h"
#include "journal_article.h"
#include "preprint.h"
#include "publication_archive.h"

#include <iostream>
#include <memory>
#include <utility>

int main()
{
    PublicationArchive archive;
    auto journal = std::make_unique<JournalArticle>(
        "10.1000/archive.1", "Archive indexes", "Bondar",
        2025, SheetCount{125}, 4);
    auto conference = std::make_unique<ConferencePaper>(
        "10.1000/archive.2", "Searching collections", "Koval",
        2025, SheetCount{70}, "Ivano-Frankivsk");
    auto draft = std::make_unique<Preprint>(
        "10.1000/archive.3", "Metadata quality", "Petrenko",
        2026, SheetCount{160}, "KSU Repository", 2);

    const JournalArticle& article = *journal;
    const ConferencePaper& paper = *conference;
    const Preprint& preprint = *draft;
    archive.add(std::move(journal));
    archive.add(std::move(conference));
    archive.add(std::move(draft));

    std::cout << "Publication archive (" << archive.size() << ")\n";
    for (std::size_t index = 0; index < archive.size(); ++index)
    {
        printCard(archive.at(index), std::cout);
    }

    std::cout << "\nJournal description: " << article.describe()
              << "\nJournal card: " << article.describe(20)
              << "\nConference venue: " << paper.getVenue()
              << "\nPreprint version: " << preprint.getVersionLabel()
              << "\n\nPublications from 2025\n";
    for (const Publication& publication : archive.findByYear(2025))
    {
        printCard(publication, std::cout);
    }

    const AccessRequest request{
        "R-17", article, {"2026-12-10", "2026-12-17"}};
    const AccessPeriod& period = request.getPeriod();
    std::cout << "\nAccess request: " << request.getReaderId()
              << " -> " << request.getPublicationDoi()
              << " (" << period.grantedOn << " to " << period.expiresOn
              << ")\n";
}
