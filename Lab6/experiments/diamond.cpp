#include <iostream>
#include <string>

class PublicationRecord
{
public:
    explicit PublicationRecord(const char* doi) : doi_(doi)
    {
        std::cout << "PublicationRecord ctor: " << doi_ << '\n';
    }

    const std::string& getDoi() const noexcept
    {
        return doi_;
    }

private:
    std::string doi_;
};

#ifdef NONVIRTUAL_DIAMOND
#define SHARED_BASE public
#else
#define SHARED_BASE public virtual
#endif

class JournalVersion : SHARED_BASE PublicationRecord
{
public:
    JournalVersion() : PublicationRecord("10.1000/journal")
    {
        std::cout << "JournalVersion ctor\n";
    }
};

class ConferenceVersion : SHARED_BASE PublicationRecord
{
public:
    ConferenceVersion() : PublicationRecord("10.1000/conference")
    {
        std::cout << "ConferenceVersion ctor\n";
    }
};

#undef SHARED_BASE

class ExtendedPaper final : public JournalVersion, public ConferenceVersion
{
public:
#ifdef NONVIRTUAL_DIAMOND
    ExtendedPaper()
#else
    ExtendedPaper() : PublicationRecord("10.1000/extended")
#endif
    {
        std::cout << "ExtendedPaper ctor\n";
    }
};

int main()
{
    const ExtendedPaper paper;
    std::cout << "sizeof(ExtendedPaper): " << sizeof(paper) << " bytes\n";

#if defined(NONVIRTUAL_DIAMOND) && !defined(CHECK_AMBIGUITY)
    std::cout << "Journal path: " << paper.JournalVersion::getDoi() << '\n'
              << "Conference path: " << paper.ConferenceVersion::getDoi() << '\n';
#else
    std::cout << "Direct access: " << paper.getDoi() << '\n';
    const PublicationRecord* record = &paper;
    std::cout << "Base pointer: " << record->getDoi() << '\n';
#endif
}
