#include "access_request.h"

#include <utility>

AccessRequest::AccessRequest(std::string readerId,
                             const Publication& publication, AccessPeriod period)
    : readerId_(std::move(readerId)), publicationDoi_(publication.getDoi()),
      period_(std::move(period))
{
}

const std::string& AccessRequest::getReaderId() const noexcept
{
    return readerId_;
}

const std::string& AccessRequest::getPublicationDoi() const noexcept
{
    return publicationDoi_;
}

const AccessPeriod& AccessRequest::getPeriod() const noexcept
{
    return period_;
}
