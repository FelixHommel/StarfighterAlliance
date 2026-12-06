#ifndef SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_BLOCKING_RESOURCE_LOADER_HPP
#define SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_BLOCKING_RESOURCE_LOADER_HPP

#include "resourceManagement/interfaces/IBlockingResourceLoader.hpp"

namespace sfa
{

template<concepts::ResourceRequest Request, typename Source>
class BlockingResourceLoader final : public IBlockingResourceLoader<Request>
{
public:
};

} // namespace sfa

#endif // !SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_BLOCKING_RESOURCE_LOADER_HPP

