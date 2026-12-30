#include <Geode/Geode.hpp>
#include <Geode/modify/LevelPage.hpp>
#include <string>
#include <vector>

using namespace geode::prelude;

class $modify(OnlinePage, LevelPage) {
    struct Fields {
        Ref<CCMenu> menu;
        std::vector<Ref<CCNode>> hidden;
    };

    void updateDynamicPage(GJGameLevel* level) {
        // pages get reused, so undo our changes before drawing the next one
        if (m_fields->menu) {
            m_fields->menu->removeFromParent();
            m_fields->menu = nullptr;
        }
        for (auto& node : m_fields->hidden) node->setVisible(true);
        m_fields->hidden.clear();

        LevelPage::updateDynamicPage(level);

        auto mod = Mod::get();
        // -1 is the "Coming Soon" page at the end of the list
        if (!level || level->m_levelID.value() != -1 || !mod->getSettingValue<bool>("enabled")) return;

        for (auto child : CCArrayExt<CCNode*>(this->getChildren())) {
            if (child->isVisible()) {
                child->setVisible(false);
                m_fields->hidden.push_back(child);
            }
        }

        std::string name = mod->getSettingValue<std::string>("level-name");
        auto banner = ButtonSprite::create(
            name.c_str(), 280, true, "bigFont.fnt", "GJ_button_01.png", 80.f, .8f
        );
        auto button = CCMenuItemSpriteExtra::create(
            banner, this, menu_selector(OnlinePage::onOnline)
        );
        button->m_scaleMultiplier = 1.05f;

        auto menu = CCMenu::create();
        auto screen = CCDirector::get()->getWinSize();
        menu->setPosition(ccp(screen.width / 2, screen.height / 2 + 45.f));
        menu->addChild(button);

        if (auto face = CCSprite::createWithSpriteFrameName("diffIcon_03_btn_001.png")) {
            face->setPosition(ccp(0.f, 65.f));
            menu->addChild(face);
        }
        auto hint = CCLabelBMFont::create("Tap to play", "goldFont.fnt");
        hint->setScale(.7f);
        hint->setPosition(ccp(0.f, -60.f));
        menu->addChild(hint);

        this->addChild(menu, 100);
        m_fields->menu = menu;
    }

    void onOnline(CCObject*) {
        std::string id = Mod::get()->getSettingValue<std::string>("online-level");
        if (id.empty()) {
            Notification::create("Add a level ID in the mod settings", NotificationIcon::Warning)->show();
            return;
        }
        // open the online level so it can be downloaded and played
        auto search = GJSearchObject::create(SearchType::MapPackOnClick, id);
        CCDirector::get()->pushScene(
            CCTransitionFade::create(.5f, LevelBrowserLayer::scene(search))
        );
    }
};
