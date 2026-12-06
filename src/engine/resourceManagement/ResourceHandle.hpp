#ifndef SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_RESOURCE_HANDLE_HPP
#define SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_RESOURCE_HANDLE_HPP

#include "resourceManagement/ResourceCache.hpp"

#include <memory>
#include <utility>

namespace sfa
{

template<typename T>
class ResourceHandle
{
public:
    [[nodiscard]] T& operator*() const noexcept { return *m_ptr; }
    [[nodiscard]] T* operator->() const noexcept { return m_ptr.get(); }
    [[nodiscard]] T& get() const noexcept { return *m_ptr; }

    ~ResourceHandle() { bool a = false; }

    ResourceHandle(const ResourceHandle&) = default;
    ResourceHandle& operator=(const ResourceHandle&) = default;
    ResourceHandle(ResourceHandle&&) = default;
    ResourceHandle& operator=(ResourceHandle&&) = default;

    bool operator<=>(const ResourceHandle<T>& other) const noexcept = default;

private:
    friend class ResourceCache<T>;

    explicit ResourceHandle(std::shared_ptr<T> p) : m_ptr{ std::move(p) } {}

    std::shared_ptr<T> m_ptr;
};

} // namespace sfa

#endif // !SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_RESOURCE_HANDLE_HPP

