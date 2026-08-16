#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(StatsPlayLayer, PlayLayer) {

    struct Fields {
        CCLabelBMFont* statsLabel = nullptr;
        int jumpCount = 0;
        float playTime = 0.f;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) {
            return false;
        }

        auto label = CCLabelBMFont::create("Jumps: 0", "bigFont.fnt");
        label->setScale(0.4f);
        label->setAnchorPoint({0.f, 1.f});

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        label->setPosition({10.f, winSize.height - 10.f});
        label->setID("stats-overlay-label"_spr);

        this->addChild(label, 100);

        m_fields->statsLabel = label;
        m_fields->jumpCount = 0;
        m_fields->playTime = 0.f;

        return true;
    }

    void update(float dt) {
        PlayLayer::update(dt);

        if (!m_fields->statsLabel) return;

        m_fields->playTime += dt;

        int minutes = static_cast<int>(m_fields->playTime) / 60;
        int seconds = static_cast<int>(m_fields->playTime) % 60;

        auto text = fmt::format(
            "Jumps: {} | Time: {:02}:{:02} | Attempt: {}",
            m_fields->jumpCount,
            minutes,
            seconds,
            this->m_attempts
        );

        m_fields->statsLabel->setString(text.c_str());
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (m_fields) {
            m_fields->jumpCount = 0;
        }
    }

    void addJump() {
        if (m_fields) {
            m_fields->jumpCount++;
        }
    }
};

class $modify(StatsPlayerObject, PlayerObject) {

    void pushButton(PlayerButton button) {
        PlayerObject::pushButton(button);

        if (auto pl = PlayLayer::get()) {
            if (auto statsLayer = typeinfo_cast<StatsPlayLayer*>(pl)) {
                if (this == pl->m_player1) {
                    statsLayer->addJump();
                }
            }
        }
    }
};
