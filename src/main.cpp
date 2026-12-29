#include <Geode/Geode.hpp>
#include <Geode/modify/LevelPage.hpp>
#include <string>

using namespace geode::prelude;

class $modify(OnlinePage, LevelPage) {
    struct Fields {
        Ref<GJGameLevel> level;
        bool showing = false;
    };

    void updateDynamicPage(GJGameLevel* level) {
        auto mod = Mod::get();
        // -1 is the "Coming Soon" page at the end of the list
        m_fields->showing = level && level->m_levelID.value() == -1 &&
            mod->getSettingValue<bool>("enabled");
        if (!m_fields->showing) return LevelPage::updateDynamicPage(level);

        if (!m_fields->level) m_fields->level = GJGameLevel::create();
        auto page = m_fields->level.data();
        page->m_levelID = 0;
        page->m_levelName = mod->getSettingValue<std::string>("level-name");
        page->m_stars = 0;
        page->m_difficulty = static_cast<GJDifficulty>(3); // Hard face
        LevelPage::updateDynamicPage(page);
    }

    void onPlay(CCObject* sender) {
        if (!m_fields->showing) return LevelPage::onPlay(sender);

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
