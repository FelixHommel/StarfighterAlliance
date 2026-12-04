#ifndef SFA_SRC_ENGINE_UTILITY_CONCEPTS_PARAMETER_PACK_UNIQUE_TYPES_HPP
#define SFA_SRC_ENGINE_UTILITY_CONCEPTS_PARAMETER_PACK_UNIQUE_TYPES_HPP

#include <type_traits>

namespace sfa::concepts
{

namespace details
{

template<typename... Ts>
struct AreUnique : std::true_type
{};

template<typename T, typename... Ts>
struct AreUnique<T, Ts...> : std::bool_constant<(!std::is_same_v<T, Ts> && ...) && AreUnique<Ts...>::value>
{};

} // namespace details

/// \brief Concept that ensures that all types of a parameter pack are unique.
template<typename... Ts> concept UniqueTypes = details::AreUnique<std::remove_cv_t<Ts>...>::value;

} // namespace sfa::concepts

#endif // !SFA_SRC_ENGINE_UTILITY_CONCEPTS_PARAMETER_PACK_UNIQUE_TYPES_HPP

