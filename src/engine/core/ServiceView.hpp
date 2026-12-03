#ifndef SFA_SRC_ENGINE_CORE_SERVICE_VIEW_HPP
#define SFA_SRC_ENGINE_CORE_SERVICE_VIEW_HPP

#include "utility/concepts/ParameterPackContains.hpp"
#include "utility/concepts/ParameterPackUniqueTypes.hpp"

#include <cstddef>
#include <tuple>
#include <type_traits>

namespace sfa
{

/// \brief A collection of services that can be used to pass resources around without having to overshare.
///
/// \tparam Ts The types that the \ref ServiceView contains. At least one type needs to be provided
///
/// \author Felix Hommel
/// \date 11/29/2026
template<typename... Ts>
    requires(sizeof...(Ts) > 0 && concepts::UniqueTypes<Ts...>)
class ServiceView
{
public:
    /// \brief Construct a new \ref ServiceView from the services that make up the view.
    ///
    /// \param s A reference to the service object.
    explicit ServiceView(Ts&... s) : m_services{ &s... } {}

    /// \brief Construct a more narrow view from a wider \ref ServiceView.
    ///
    /// \tparam Us The types of the wider view
    ///
    /// \param wider The wider \ref ServiceView
    template<typename... Us>
        requires(sizeof...(Us) > 0 && sizeof...(Ts) < sizeof...(Us) && (concepts::PackContains<Ts, Us...> && ...))
    ServiceView(const ServiceView<Us...>& wider) : m_services{ &wider.template get<Ts>()... }
    {}

    template<typename T>
        requires concepts::PackContains<std::remove_cv_t<T>, std::remove_cv_t<Ts>...>
    [[nodiscard]] auto& get() const
    {
        constexpr auto index{ ServiceIndex<std::remove_cv_t<T>, std::remove_cv_t<Ts>...>::value };

        return *std::get<index>(m_services);
    }

private:
    template<typename X, typename... Xs>
    struct ServiceIndex;

    template<typename X, typename... Xs>
    struct ServiceIndex<X, X, Xs...> : std::integral_constant<std::size_t, 0>
    {};

    template<typename X, typename Y, typename... Xs>
    struct ServiceIndex<X, Y, Xs...> : std::integral_constant<std::size_t, 1 + ServiceIndex<X, Xs...>::value>
    {};

    std::tuple<Ts*...> m_services;
};

/// \brief Template deduction guide to simplify initialization of \ref ServiceView objects.
template<typename... Ts>
ServiceView(Ts&...) -> ServiceView<Ts...>;

} // namespace sfa

#endif // !SFA_SRC_ENGINE_CORE_SERVICE_VIEW_HPP

