#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <string>

using namespace geode::prelude;

class $modify(OnlineLevelSelect, LevelSelectLayer) {
    bool init(int page) {
        if (!LevelSelectLayer::init(page)) return false;
        if (!Mod::get()->getSettingValue<bool>("enabled")) return true;

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Online Level"), this,
            menu_selector(OnlineLevelSelect::onOnlineLevel)
        );
        button->setID("online-level-button"_spr);

        auto menu = CCMenu::create();
        menu->setID("online-level-menu"_spr);
        menu->addChild(button);
        menu->setPosition(ccp(80.f, 28.f)); // bottom left corner
        this->addChild(menu, 100);
        return true;
    }

    void onOnlineLevel(CCObject*) {
        std::string ids = Mod::get()->getSettingValue<std::string>("online-level");
        if (ids.empty()) {
            Notification::create("Add a level ID in the mod settings", NotificationIcon::Warning)->show();
            return;
        }
        // shows exactly the levels with these IDs
        auto search = GJSearchObject::create(SearchType::MapPackOnClick, ids);
        CCDirector::get()->pushScene(
            CCTransitionFade::create(.5f, LevelBrowserLayer::scene(search))
        );
    }
};
