#pragma once

/**
 * @file
 * @brief Register @c rig.font\.* codecs on a document serializer registry.
 * @details Call from rigFont::setup with `ecs->serializers()`.
 */

namespace rigkit {
namespace project {
class ComponentSerializerRegistry;
}

namespace font {

void registerProjectSerializers(project::ComponentSerializerRegistry& registry);

} // namespace font
} // namespace rigkit
