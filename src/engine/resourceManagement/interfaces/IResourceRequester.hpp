#ifndef SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_INTERFACES_I_RESOURCE_REQUESTER_HPP
#define SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_INTERFACES_I_RESOURCE_REQUESTER_HPP

#include "resourceManagement/ResourceRequest.hpp"

namespace sfa
{

class IResourceRequester
{
public:
    IResourceRequester() = default;
    virtual ~IResourceRequester() = default;

    IResourceRequester(const IResourceRequester&) = default;
    IResourceRequester& operator=(const IResourceRequester&) = default;
    IResourceRequester(IResourceRequester&&) noexcept = default;
    IResourceRequester& operator=(IResourceRequester&&) noexcept = default;

    virtual void request(const ResourceRequest&) = 0;
};

} // namespace sfa

#endif // !SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_INTERFACES_I_RESOURCE_REQUESTER_HPP

