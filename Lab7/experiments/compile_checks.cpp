#include "publication.h"

#if defined(ABSTRACT_OBJECT)
Publication impossible{"10.1000/x", "Title", "Author", 2025};
#elif defined(ABSTRACT_PARAMETER)
void takeByValue(Publication)
{
}
#elif defined(WRONG_OVERRIDE)
class MissingConst : public Publication
{
public:
    std::string describe() override;
};
#endif
