#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

int getBurgers() {
    return Mod::get()->getSavedValue<int>("burgers", 0);
}
void addBurgers(int amount) {
    Mod::get()->setSavedValue("burgers", getBurgers() + amount);
}

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto winSize = CCDirector::get()->getWinSize();
        auto burgers = getBurgers();

        // Dark background pill
        auto bg = CCScale9Sprite::create("square.png");
        bg->setContentSize({ 110, 45 });
        bg->setColor({ 0, 0, 0 });
        bg->setOpacity(140);
        bg->setPosition({ 65, winSize.height - 30 });
        this->addChild(bg);

        // Burger icon
        auto burgerIcon = CCSprite::create("burger.png"_spr);
        burgerIcon->setScale(0.35f);
        burgerIcon->setPosition({ 35, winSize.height - 30 });
        this->addChild(burgerIcon);

        // Burger count
        auto label = CCLabelBMFont::create(fmt::format("{}", burgers).c_str(), "bigFont.fnt");
        label->setScale(0.7f);
        label->setPosition({ 80, winSize.height - 30 });
        this->addChild(label);

        return true;
    }
};

class $modify(MyPlayLayer, PlayLayer) {
    void levelComplete() {
        PlayLayer::levelComplete();

        auto level = this->m_level;
        if (!level) return;

        int reward = 5; // Normal level
        if (level->m_demon != 0) {
            reward = 10; // Demon level
        }

        addBurgers(reward);
        Notification::create(fmt::format("+{} Burger!", reward), NotificationIcon::Success)->show();
    }
};
