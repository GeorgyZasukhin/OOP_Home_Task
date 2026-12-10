#include <iostream>

#ifdef STATIC_BINDING
#define DESCRIBE_VIRTUAL
#define DESCRIBE_OVERRIDE
#else
#define DESCRIBE_VIRTUAL virtual
#define DESCRIBE_OVERRIDE override
#endif

// Конкретна база дає змогу окремо показати зрізання.
class Publication
{
public:
    virtual ~Publication() = default;

    DESCRIBE_VIRTUAL const char* describe() const
    {
        return "Publication";
    }
};

class JournalArticle final : public Publication
{
public:
    const char* describe() const DESCRIBE_OVERRIDE
    {
        return "Journal article";
    }
};

class ConferencePaper final : public Publication
{
public:
    const char* describe() const DESCRIBE_OVERRIDE
    {
        return "Conference paper";
    }
};

#undef DESCRIBE_VIRTUAL
#undef DESCRIBE_OVERRIDE

void showByReference(const Publication& item)
{
    std::cout << "By reference: " << item.describe() << '\n';
}

void showByValue(Publication item)
{
    std::cout << "By value: " << item.describe() << '\n';
}

int main()
{
    const JournalArticle article;
    const ConferencePaper paper;
    showByReference(article);
    showByReference(paper);
    showByValue(article);
}
