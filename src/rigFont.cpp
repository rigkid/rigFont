#include "rigFont.h"

#include "core/RigKitEngine.h"
#include "core/pack/MPack.h"
#include "core/pack/PackRegistry.h"
#include "FontSerializers.h"
#include "rigProject.h"

#include <spdlog/spdlog.h>

namespace rigkit {

rigFont::rigFont() : IPack("rigFont") {}

bool rigFont::init() {
	spdlog::info("[rigFont] init");
	return true;
}

void rigFont::setup() {
	auto* engine = getEngine();
	if (engine) {
		if (auto* packs = engine->getPackManager()) {
			if (auto doc = std::dynamic_pointer_cast<rigProject>(packs->getPack("rigProject"))) {
				font::registerProjectSerializers(doc->serializer().registry());
				spdlog::info("[rigFont] registered font codecs on rigProject");
			} else {
				spdlog::warn("[rigFont] rigProject not loaded - font .rig codecs skipped");
			}
		}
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
