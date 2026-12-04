#ifndef SFA_SRC_ENGINE_UTILITY_CONCEPTS_PARAMETER_PACK_CONTAINS_HPP
#define SFA_SRC_ENGINE_UTILITY_CONCEPTS_PARAMETER_PACK_CONTAINS_HPP

#include <type_traits>

namespace sfa::concepts
{

/// \brief A concept that requires the parameter pack \p Ts to contain the \p T type.
template<typename T, typename... Ts> concept PackContains = (std::is_same_v<T, Ts> || ...);

} // namespace sfa::concepts

#endif // !SFA_SRC_ENGINE_UTILITY_CONCEPTS_PARAMETER_PACK_CONTAINS_HPP

