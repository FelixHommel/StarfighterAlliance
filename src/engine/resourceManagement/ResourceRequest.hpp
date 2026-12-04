#ifndef SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_RESOURCE_REQUEST_HPP
#define SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_RESOURCE_REQUEST_HPP

#include <filesystem>
#include <optional>
#include <string>
#include <variant>

namespace sfa
{

/// \brief Containing information needed to load and upload a shader program.
///
/// \author Felix Hommel
/// \date 2/15/2026
struct ShaderLoadRequest
{
    std::string name;
    std::filesystem::path vert;
    std::filesystem::path frag;
    std::optional<std::filesystem::path> geom{ std::nullopt };
};

/// \brief Containing information needed to load and upload a texture.
///
/// \author Felix Hommel
/// \date 2/15/2026
struct TextureLoadRequest
{
    std::string name;
    std::filesystem::path filepath;
};

using ResourceRequest = std::variant<ShaderLoadRequest, TextureLoadRequest>;

} // namespace sfa

#endif // !SFA_SRC_ENGINE_RESOURCE_MANAGEMENT_RESOURCE_REQUEST_HPP

