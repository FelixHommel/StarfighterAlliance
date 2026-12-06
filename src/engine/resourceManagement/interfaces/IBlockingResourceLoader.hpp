#ifndef SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_INTERFACES_I_BLOCKING_RESOURCE_LOADER_HPP
#define SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_INTERFACES_I_BLOCKING_RESOURCE_LOADER_HPP

#include "resourceManagement/ResourceError.hpp"
#include "resourceManagement/ResourceHandle.hpp"
#include "utility/concepts/ResourceRequest.hpp"

#include <expected>

namespace sfa
{

template<concepts::ResourceRequest Request>
class IBlockingResourceLoader
{
public:
    using Resource = Request::Resource;

    IBlockingResourceLoader() = default;
    virtual ~IBlockingResourceLoader() = default;

    IBlockingResourceLoader(const IBlockingResourceLoader&) = default;
    IBlockingResourceLoader& operator=(const IBlockingResourceLoader&) = default;
    IBlockingResourceLoader(IBlockingResourceLoader&&) noexcept = default;
    IBlockingResourceLoader& operator=(IBlockingResourceLoader&&) noexcept = default;

    [[nodiscard]] virtual std::expected<ResourceHandle<Resource>, ResourceError> load(const Request&) = 0;
};

} // namespace sfa

#endif // !SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_INTERFACES_I_BLOCKING_RESOURCE_LOADER_HPP

