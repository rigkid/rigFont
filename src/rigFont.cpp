#include "rigFont.h"

#include "core/RigKitEngine.h"
#include "core/pack/MPack.h"
#include "core/pack/PackRegistry.h"
#include "ecs/MEcs.h"
#include "FontSerializers.h"

#include <spdlog/spdlog.h>

namespace rigkit {

rigFont::rigFont() : IPack("rigFont") {}

bool rigFont::init() {
	spdlog::info("[rigFont] init");
	return true;
}

void rigFont::setup() {
	auto* engine = getEngine();
	auto* ecs = engine ? engine->getECSManager() : nullptr;
	if (ecs) {
		font::registerProjectSerializers(ecs->serializers());
		spdlog::info("[rigFont] registered font codecs");
	}
	spdlog::info("[rigFont] setup (shape / reconstruct)");
}

} // namespace rigkit

namespace {
struct rigFontRegistrar {
	rigFontRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigFont", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigFont>());
		});
	}
};
static rigFontRegistrar rigFont_auto_reg;
} // namespace
