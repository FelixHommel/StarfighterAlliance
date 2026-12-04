#ifndef SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_INTERFACES_I_BLOCKING_RESOURCE_REQUESTER_HPP
#define SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_INTERFACES_I_BLOCKING_RESOURCE_REQUESTER_HPP

#include "resourceManagement/ResourceRequest.hpp"

namespace sfa
{

class IBlockingResourceRequester
{
public:
    IBlockingResourceRequester() = default;
    virtual ~IBlockingResourceRequester() = default;

    IBlockingResourceRequester(const IBlockingResourceRequester&) = default;
    IBlockingResourceRequester& operator=(const IBlockingResourceRequester&) = default;
    IBlockingResourceRequester(IBlockingResourceRequester&&) noexcept = default;
    IBlockingResourceRequester& operator=(IBlockingResourceRequester&&) noexcept = default;

    virtual void load(const ResourceRequest&) = 0;
};

} // namespace sfa

#endif // !SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_INTERFACES_I_BLOCKING_RESOURCE_REQUESTER_HPP

