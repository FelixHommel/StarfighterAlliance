#ifndef SFA_SRC_ENGINE_UTILITY_CONCEPTS_RESOURCE_REQUEST_HPP
#define SFA_SRC_ENGINE_UTILITY_CONCEPTS_RESOURCE_REQUEST_HPP

#include <concepts>
#include <string_view>

namespace sfa::concepts
{

/// \brief A concept that validates whether a type \p Request qualifies as a ResourceRequest.
template<typename Request>
concept ResourceRequest = std::copy_constructible<Request> && requires(const Request& r) {
    typename Request::Resource;
    { r.key } -> std::convertible_to<std::string_view>;
};

} // namespace sfa::concepts

#endif // !SFA_SRC_ENGINE_UTILITY_CONCEPTS_RESOURCE_REQUEST_HPP

