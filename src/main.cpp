#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/cocos/menu_nodes/CCMenu.h>
#include <Geode/cocos/sprite_nodes/CCSprite.h> // <-- исправленный путь

using namespace geode::prelude;

class $modify(MyPlayLayer, PlayLayer) {
    CCMenuItemSpriteExtra* m_invisibleButton = nullptr;

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;

        auto spr = CCSprite::create();
        if (!spr) return true;

        m_invisibleButton = CCMenuItemExt::createSpriteExtra(
            spr,
            [this](CCMenuItemSpriteExtra* sender) {}
        );

        float x = Mod::get()->getSettingValue<float>("button-x");
        float y = Mod::get()->getSettingValue<float>("button-y");
        m_invisibleButton->setPosition({x, y});

        auto menu = CCMenu::create();
        menu->addChild(m_invisibleButton);
        menu->setPosition({0, 0});
        this->addChild(menu, 100);

        listenForSettingChanges<float>("button-x", [this](float newX) {
            if (m_invisibleButton) m_invisibleButton->setPositionX(newX);
        });
        listenForSettingChanges<float>("button-y", [this](float newY) {
            if (m_invisibleButton) m_invisibleButton->setPositionY(newY);
        });

        this->addEventListener<keybinds::InvokeBindFilter>(
            [this](keybinds::InvokeBindEvent* event) {
                if (event->isDown() && m_invisibleButton) {
                    m_invisibleButton->activate();
                }
                return ListenerResult::Propagate;
            },
            "trigger-key"_spr
        );

        return true;
    }
};
