#pragma once

#include "publication.h"

#include <string>

struct AccessPeriod
{
    std::string grantedOn;
    std::string expiresOn;
};

class AccessRequest
{
public:
    AccessRequest(std::string readerId, const Publication& publication,
                  AccessPeriod period);

    const std::string& getReaderId() const noexcept;
    const std::string& getPublicationDoi() const noexcept;
    const AccessPeriod& getPeriod() const noexcept;

private:
    std::string readerId_;
    std::string publicationDoi_;
    AccessPeriod period_;
};
