#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "access_request.h"
#include "conference_paper.h"
#include "journal_article.h"
#include "preprint.h"
#include "publication_archive.h"

#include <limits>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>

namespace
{
    auto journal()
    {
        return std::make_unique<JournalArticle>(
            "10.1000/j", "Indexes", "Bondar", 2025, 4,
            SheetCount{125}, SheetCount{15},
            std::vector<std::string>{"Hnatiuk", "Koval"});
    }

    auto conference()
    {
        return std::make_unique<ConferencePaper>(
            "10.1000/c", "Searching", "Koval", 2025,
            "Ivano-Frankivsk", 28000, 2);
    }

    auto preprint()
    {
        return std::make_unique<Preprint>(
            "10.1000/p", "Metadata", "Petrenko", 2026,
            SheetCount{160}, "KSU Repository", 2, 0);
    }

    class TrackedPublication final : public Publication
    {
    public:
        explicit TrackedPublication(int& destroyed)
            : Publication("10.1000/test", "Tracked", "Tester", 2025),
              destroyed_(destroyed)
        {
        }

        ~TrackedPublication() override
        {
            ++destroyed_;
        }

        std::string describe() const override
        {
            return "Tracked";
        }

        SheetCount getVolume() const override
        {
            return SheetCount{1};
        }

        std::size_t getCoauthorCount() const noexcept override
        {
            return 0;
        }

        TrackedPublication* clone() const override
        {
            return new TrackedPublication(*this);
        }

    private:
        int& destroyed_;
    };
}

static_assert(std::is_abstract_v<Publication>);
static_assert(std::has_virtual_destructor_v<Publication>);

TEST_CASE("dispatch")
{
    const std::unique_ptr<Publication> item = journal();
    CHECK(item->describe() == "10.1000/j | Journal #4: Indexes (Bondar, 2025)");
    CHECK(item->getVolume() == SheetCount{140});
    CHECK(item->getCoauthorCount() == 2);

    std::ostringstream out;
    printPublication(*item, out);
    printPublication(*conference(), out);
    CHECK(out.str() ==
          "10.1000/j | Journal #4: Indexes (Bondar, 2025)"
          " | 1.40 author sheets | coauthors: 2\n"
          "10.1000/c | Conference at Ivano-Frankivsk: Searching (Koval, 2025)"
          " | 0.70 author sheets | coauthors: 1\n");
}

TEST_CASE("characteristics")
{
    const std::unique_ptr<Publication> article = journal();
    const std::unique_ptr<Publication> paper = conference();
    CHECK(article->getVolume() != paper->getVolume());
    CHECK(article->getCoauthorCount() == 2);
    CHECK(paper->getCoauthorCount() == 1);
    const ConferencePaper lower{
        "10.1000/a", "A", "Author", 2025, "Kyiv", 40199, 1};
    const ConferencePaper upper{
        "10.1000/b", "B", "Author", 2025, "Kyiv", 40200, 1};
    CHECK(lower.getVolume() == SheetCount{100});
    CHECK(upper.getVolume() == SheetCount{101});
}

TEST_CASE("total_volume")
{
    PublicationArchive archive;
    CHECK(archive.totalVolume() == SheetCount{});
    archive.add(journal());
    archive.add(conference());
    CHECK(archive.totalVolume() == SheetCount{210});
    archive.add(preprint());
    CHECK(archive.totalVolume() == SheetCount{370});
}

TEST_CASE("filter")
{
    PublicationArchive archive;
    archive.add(journal());
    archive.add(conference());
    archive.add(preprint());
    const auto descriptions = archive.filterDescriptions(
        [](const Publication& item) { return item.getCoauthorCount() > 0; });
    REQUIRE(descriptions.size() == 2);
    CHECK(descriptions[0] == archive.at(0).describe());
    CHECK(descriptions[1] == archive.at(1).describe());
    const auto recent = archive.filterDescriptions(
        [](const Publication& item) { return item.getYear() >= 2030; });
    CHECK(recent.empty());
}

TEST_CASE("maximum")
{
    PublicationArchive archive;
    CHECK(archive.mostCoauthors() == nullptr);
    archive.add(conference());
    archive.add(journal());
    archive.add(journal());
    const Publication* best = archive.mostCoauthors();
    REQUIRE(best != nullptr);
    CHECK(best == &archive.at(1));
    CHECK(best->getCoauthorCount() == 2);
}

TEST_CASE("clone")
{
    const auto article = journal();
    const Publication& original = *article;
    const auto copy = original.cloneOwned();
    REQUIRE(copy);
    CHECK(copy.get() != &original);
    const Publication& copyRef = *copy;
    CHECK(typeid(copyRef) == typeid(JournalArticle));
    CHECK(copy->describe() == original.describe());
    CHECK(copy->getVolume() == original.getVolume());
    CHECK(copy->getCoauthorCount() == original.getCoauthorCount());

    const std::unique_ptr<JournalArticle> typed{article->clone()};
    CHECK(typed->getIssueNumber() == 4);
    const auto paper = conference()->cloneOwned();
    const Publication& paperRef = *paper;
    CHECK(typeid(paperRef) == typeid(ConferencePaper));
    CHECK(paper->getVolume() == SheetCount{70});
    const auto draft = preprint()->cloneOwned();
    const Publication& draftRef = *draft;
    CHECK(typeid(draftRef) == typeid(Preprint));
    CHECK(draft->getVolume() == SheetCount{160});
}

TEST_CASE("destruction")
{
    int destroyed = 0;
    {
        PublicationArchive archive;
        archive.add(std::make_unique<TrackedPublication>(destroyed));
        archive.add(std::make_unique<TrackedPublication>(destroyed));
        CHECK(destroyed == 0);
    }
    CHECK(destroyed == 2);
}

TEST_CASE("extension")
{
    PublicationArchive archive;
    archive.add(journal());
    archive.add(conference());
    archive.add(preprint());

    std::ostringstream out;
    archive.printCatalog(out);
    CHECK(out.str().find("10.1000/p | Preprint KSU Repository v2")
          != std::string::npos);
    CHECK(archive.totalVolume() == SheetCount{370});
    const auto descriptions = archive.filterDescriptions(
        [](const Publication& item) { return item.getYear() == 2026; });
    REQUIRE(descriptions.size() == 1);
    CHECK(descriptions[0] == archive.at(2).describe());
}

TEST_CASE("clear")
{
    int destroyed = 0;
    PublicationArchive archive;
    for (int round = 0; round < 30; ++round)
    {
        archive.add(std::make_unique<TrackedPublication>(destroyed));
        archive.add(std::make_unique<TrackedPublication>(destroyed));
        archive.clear();
        CHECK(archive.size() == 0);
        CHECK(archive.mostCoauthors() == nullptr);
        CHECK(destroyed == (round + 1) * 2);
    }
}

TEST_CASE("validation")
{
    const auto construct = [](int issue, SheetCount text, SheetCount appendix)
    {
        return JournalArticle{
            "10.1000/j", "Title", "Author", 2025, issue, text, appendix, {}};
    };
    CHECK_THROWS_AS(construct(0, SheetCount{1}, SheetCount{}),
                    std::invalid_argument);
    CHECK_THROWS_AS(construct(1, SheetCount{-1}, SheetCount{}),
                    std::invalid_argument);
    CHECK_THROWS_AS(
        construct(1, SheetCount{std::numeric_limits<std::int32_t>::max()},
                  SheetCount{1}),
        std::overflow_error);

    const auto invalidConference = []
    {
        return ConferencePaper{
            "10.1000/c", "Title", "Author", 2025, "Kyiv", 28000, 0};
    };
    CHECK_THROWS_AS(invalidConference(), std::invalid_argument);

    PublicationArchive archive;
    CHECK_THROWS_AS(archive.add(nullptr), std::invalid_argument);
    CHECK(archive.size() == 0);
}

TEST_CASE("access_request")
{
    PublicationArchive archive;
    archive.add(journal());
    const AccessRequest request{"R-17", archive.at(0),
                                {"2026-12-10", "2026-12-17"}};
    archive.clear();
    CHECK(request.getPublicationDoi() == "10.1000/j");
    CHECK(request.getPeriod().expiresOn == "2026-12-17");
    CHECK(request.getReaderId() == "R-17");
}
