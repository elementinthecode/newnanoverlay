#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(NaNPauseLayer, PauseLayer) {
	struct Fields {
		CCNode* overlay = nullptr;
	};

	void customSetup() {
		PauseLayer::customSetup();

		auto spr = ButtonSprite::create("NaN");
		auto btn = CCMenuItemSpriteExtra::create(
			spr, this, menu_selector(NaNPauseLayer::onNaN)
		);

		auto menu = CCMenu::create();
		menu->addChild(btn);

		auto winSize = CCDirector::get()->getWinSize();
		menu->setPosition({ winSize.width - 50.f, 40.f });
		this->addChild(menu);
	}

	void onNaN(CCObject*) {
		auto fields = m_fields.self();

		// toggle off
		if (fields->overlay) {
			fields->overlay->removeFromParent();
			fields->overlay = nullptr;
			return;
		}

		// toggle on: placeholder, swap for the real frame image later
		auto winSize = CCDirector::get()->getWinSize();
		auto overlay = CCLayerColor::create({ 255, 0, 255, 120 }, winSize.width, winSize.height);
		overlay->setZOrder(100);
		this->addChild(overlay);
		fields->overlay = overlay;
	}
};
