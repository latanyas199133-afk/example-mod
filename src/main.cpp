#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) {
			return false;
		}

		// Create a button using a built-in Geometry Dash sprite
		auto myButton = CCMenuItemSpriteExtra::create(
			CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png"),
			this,
			menu_selector(MyMenuLayer::onMyButton)
		);

		// Add it to the bottom menu bar (requires Node IDs mod installed)
		if (auto menu = this->getChildByID("bottom-menu")) {
			menu->addChild(myButton);
			myButton->setID("my-custom-button"_spr);
			menu->updateLayout();
		}

		return true;
	}

	void onMyButton(CCObject*) {
		FLAlertLayer::create(
			"It Works!",
			"Your custom Geometry Dash 2.2081 mod is running!",
			"Awesome"
		)->show();
	}
};
