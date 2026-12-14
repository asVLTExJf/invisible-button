#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/cocos/menu_nodes/CCMenu.h>
#include <Geode/binding/CCSprite.hpp>

using namespace geode::prelude;

class $modify(MyPlayLayer, PlayLayer) {
    CCMenuItemSpriteExtra* m_invisibleButton = nullptr;

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;

        // Полностью прозрачный спрайт (1x1)
        auto spr = CCSprite::create();
        if (!spr) return true;

        // Создаём невидимую кнопку через современный CCMenuItemExt
        m_invisibleButton = CCMenuItemExt::createSpriteExtra(
            spr,
            [this](CCMenuItemSpriteExtra* sender) {
                // callback не нужен, кнопка активируется вручную
            }
        );

        // Позиция из настроек мода
        float x = Mod::get()->getSettingValue<float>("button-x");
        float y = Mod::get()->getSettingValue<float>("button-y");
        m_invisibleButton->setPosition({x, y});

        // Кнопка должна быть внутри CCMenu
        auto menu = CCMenu::create();
        menu->addChild(m_invisibleButton);
        menu->setPosition({0, 0});
        this->addChild(menu, 100);

        // Реакция на изменение позиции в настройках
        listenForSettingChanges<float>("button-x", [this](float newX) {
            if (m_invisibleButton) m_invisibleButton->setPositionX(newX);
        });
        listenForSettingChanges<float>("button-y", [this](float newY) {
            if (m_invisibleButton) m_invisibleButton->setPositionY(newY);
        });

        // Слушаем нажатие выбранной клавиши
        this->addEventListener<keybinds::InvokeBindFilter>(
            [this](keybinds::InvokeBindEvent* event) {
                if (event->isDown() && m_invisibleButton) {
                    m_invisibleButton->activate(); // имитируем нажатие
                }
                return ListenerResult::Propagate;
            },
            "trigger-key"_spr
        );

        return true;
    }
};
