#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <chrono>
#include <string_view>
#include <unordered_map>
#include <algorithm>

using namespace geode::prelude;

namespace {
constexpr char kCaptionID[] = "xkdnfh.hanguldash/caption";
const std::unordered_map<std::string_view, const char*> kTranslations {
#include "translations.inc"
};
const std::unordered_map<std::string_view, const char*> kMainButtons {
    {"play-button", "플레이"}, {"garage-button", "아이콘"},
    {"creator-button", "레벨 제작"}, {"settings-button", "설정"},
    {"achievements-button", "업적"}, {"stats-button", "통계"}
};

const std::unordered_map<std::string_view, const char*> kPauseButtons {
    {"resume-button", "계속하기"}, {"restart-button", "재도전"},
    {"practice-button", "연습 모드"}, {"normal-button", "일반 모드"},
    {"exit-button", "나가기"}
};

bool isExcluded(CCNode* node) {
    auto id = node->getID();
    return id == kCaptionID || id == "level-name" || id == "level-name-label" ||
        id == "username" || id == "username-label" || id == "creator-name" ||
        typeinfo_cast<CCTextInputNode*>(node) != nullptr;
}

void translateLabel(CCLabelBMFont* label) {
    auto text = label->getString();
    if (!text || !*text) return;
    auto it = kTranslations.find(text);
    if (it == kTranslations.end() || it->first == it->second) return;
    // Only replace the game's own standard bitmap fonts.
    auto font = label->getFntFile();
    if (!font) return;
    std::string_view path(font);
    if (path.find("bigFont") == std::string_view::npos &&
        path.find("goldFont") == std::string_view::npos &&
        path.find("chatFont") == std::string_view::npos &&
        path.find("gjFont") == std::string_view::npos) return;
    auto old = label->getContentSize();
    auto sx = label->getScaleX();
    auto sy = label->getScaleY();
    if (old.width <= 0 || old.height <= 0 || sx == 0 || sy == 0) return;
    // Keep the existing node (menu callbacks, anchors, colors and opacity).
    label->setFntFile("Hangul.fnt"_spr);
    label->setString(it->second);
    auto size = label->getContentSize();
    if (size.width > 0 && size.height > 0) {
        auto ratio = std::min(old.height / size.height, old.width / size.width);
        label->setScaleX(sx * ratio);
        label->setScaleY(sy * ratio);
    }
}

void captionButton(CCNode* node, const std::unordered_map<std::string_view, const char*>& buttons) {
    auto found = buttons.find(node->getID());
    if (found == buttons.end() || node->getChildByID(kCaptionID)) return;
    auto button = typeinfo_cast<CCMenuItemSpriteExtra*>(node);
    if (!button) return;
    auto label = CCLabelBMFont::create(found->second, "Hangul.fnt"_spr);
    if (!label) return;
    auto size = button->getContentSize();
    if (size.width < 1 || size.height < 1) return;
    label->setID(kCaptionID);
    label->limitLabelWidth(std::max(24.f, size.width * 0.9f), 0.33f, 0.05f);
    label->setAnchorPoint({0.5f, 1.f});
    label->setPosition({size.width * 0.5f, -2.f});
    button->addChild(label, 20);
}

void walk(CCNode* node, bool translate, bool mainMenu, bool pauseMenu = false, unsigned depth = 0) {
    if (!node || depth > 48 || !node->isVisible() || isExcluded(node)) return;
    // Never walk level objects, gameplay text or the editor contents.
    if (typeinfo_cast<GJBaseGameLayer*>(node)) return;
    if (typeinfo_cast<MenuLayer*>(node)) { translate = true; mainMenu = true; }
    if (typeinfo_cast<CreatorLayer*>(node) || typeinfo_cast<LevelSearchLayer*>(node) ||
        typeinfo_cast<GJGarageLayer*>(node) || typeinfo_cast<OptionsLayer*>(node) ||
        typeinfo_cast<MoreOptionsLayer*>(node) || typeinfo_cast<PauseLayer*>(node)) {
        translate = true;
    }
    if (typeinfo_cast<PauseLayer*>(node)) pauseMenu = true;
    if (pauseMenu) captionButton(node, kPauseButtons);
    else if (mainMenu) captionButton(node, kMainButtons);
    if (auto label = typeinfo_cast<CCLabelBMFont*>(node)) {
        if (translate) translateLabel(label);
        return;
    }
    if (auto children = node->getChildren()) {
        for (auto child : CCArrayExt<CCNode*>(children)) {
            walk(child, translate, mainMenu, pauseMenu, depth + 1);
        }
    }
}
} // namespace

class $modify(HangulDirector, CCDirector) {
    void drawScene() {
        // UI scan on the game thread, throttled independently of FPS.
        using Clock = std::chrono::steady_clock;
        static auto nextScan = Clock::time_point{};
        auto now = Clock::now();
        if (now >= nextScan) {
            nextScan = now + std::chrono::milliseconds(350);
            if (!PlayLayer::get() && !LevelEditorLayer::get()) {
                walk(this->getRunningScene(), false, false);
            }
        }
        CCDirector::drawScene();
    }
};

class $modify(HangulPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        walk(this, true, false, true);
    }
};
