#include <Geode/modify/PauseLayer.hpp>
#include <class/IVSettingsLayer.hpp>

using namespace geode::prelude;

struct PauseLayerHook : Modify<PauseLayerHook, PauseLayer> {
    $override
    void customSetup() {
        PauseLayer::customSetup();
        if (!Mod::get()->getSettingValue<bool>("ui-setting-in-pause")) return;

        // menu rieng, dat o ben phai man hinh
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        menu->setID("settings-menu"_spr);

        auto settingBtn = CCMenuItemSpriteExtra::create(
            CircleButtonSprite::createWithSprite("settingsIcon.png"_spr, 1.f, CircleBaseColor::Green, CircleBaseSize::Tiny),
            this, menu_selector(PauseLayerHook::onIVSetting)
        );
        settingBtn->setPosition({winSize.width - 35.f, winSize.height * 0.45f});
        menu->addChild(settingBtn);
        this->addChild(menu, 10);
    }
    void onIVSetting(CCObject*) {
        if (PlayLayer::get()->m_levelSettings->m_platformerMode) {
            inputs_viewer::SettingsLayer::create(inputs_viewer::LevelSettingsType::Platformer, true)->show();
        } else {
            inputs_viewer::SettingsLayer::create(inputs_viewer::LevelSettingsType::Classic, true)->show();
        }
    }
};
