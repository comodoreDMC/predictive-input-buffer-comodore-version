#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/modify/PauseLayer.hpp>
#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif
#include <cstdio>

using namespace geode::prelude;

namespace {

struct Preset { int normal; int wave; };
constexpr Preset PRESETS[] = {{2,2}, {4,4}, {8,8}, {16,8}, {32,16}, {48,24}};
constexpr int PRESET_COUNT = 6;

void applyPreset(int i) {
    Mod::get()->setSettingValue<int64_t>("ticks-normal", PRESETS[i].normal);
    Mod::get()->setSettingValue<int64_t>("ticks-wave", PRESETS[i].wave);
    Mod::get()->setSettingValue<bool>("enabled", true);
}

#ifdef GEODE_IS_WINDOWS
bool s_ownConsole = false;

void setConsole(bool show) {
    FILE* f;
    if (show) {
        // Si ya hay una consola (la de Geode), no la tocamos
        if (s_ownConsole || GetConsoleWindow() || !AllocConsole()) return;
        freopen_s(&f, "CONOUT$", "w", stdout);
        SetConsoleTitleA("Predictive Input Buffer");
        s_ownConsole = true;
        printf("[InputBuffer] Consola activada\n");
    } else if (s_ownConsole) {
        freopen_s(&f, "NUL", "w", stdout);
        FreeConsole();
        s_ownConsole = false;
    }
}
#endif

class BufferMenu : public geode::Popup {
protected:
    CCLabelBMFont* m_state = nullptr;
    CCLabelBMFont* m_normal = nullptr;
    CCLabelBMFont* m_wave = nullptr;
    CCLabelBMFont* m_extra = nullptr;

    CCLabelBMFont* addLabel(float x, float y, float scale) {
        auto label = CCLabelBMFont::create("", "bigFont.fnt");
        label->setScale(scale);
        m_mainLayer->addChildAtPosition(label, Anchor::BottomLeft, ccp(x, y));
        return label;
    }

    void addButton(char const* text, float x, float y, int tag, SEL_MenuHandler callback) {
        auto sprite = ButtonSprite::create(text);
        sprite->setScale(0.5f);
        auto button = CCMenuItemSpriteExtra::create(sprite, this, callback);
        button->setTag(tag);
        m_buttonMenu->addChildAtPosition(button, Anchor::BottomLeft, ccp(x, y));
    }

    bool init() {
        if (!Popup::init(360.f, 240.f)) return false;
        this->setTitle("Predictive Input Buffer");

        m_state = this->addLabel(100.f, 185.f, 0.45f);
        this->addButton("ON / OFF", 265.f, 185.f, 0, menu_selector(BufferMenu::onToggle));

        m_normal = this->addLabel(80.f, 150.f, 0.4f);
        m_wave = this->addLabel(80.f, 117.f, 0.4f);
        char const* names[] = {"-4", "-1", "+1", "+4"};
        for (int i = 0; i < 4; i++) {
            float x = 185.f + i * 45.f;
            this->addButton(names[i], x, 150.f, i, menu_selector(BufferMenu::onStep));
            this->addButton(names[i], x, 117.f, i + 4, menu_selector(BufferMenu::onStep));
        }

        this->addButton("Log", 100.f, 82.f, 1, menu_selector(BufferMenu::onToggle));
#ifdef GEODE_IS_WINDOWS
        this->addButton("Consola", 260.f, 82.f, 2, menu_selector(BufferMenu::onToggle));
#endif
        m_extra = this->addLabel(180.f, 56.f, 0.3f);

        char const* presets[] = {"2/2", "4/4", "8/8", "16/8", "32/16", "48/24"};
        for (int i = 0; i < PRESET_COUNT; i++) {
            this->addButton(presets[i], 40.f + i * 56.f, 28.f, i, menu_selector(BufferMenu::onPreset));
        }

        this->refresh();
        return true;
    }

    void refresh() {
        auto mod = Mod::get();
        m_state->setString(mod->getSettingValue<bool>("enabled") ? "Buffer: ON" : "Buffer: OFF");
        m_normal->setString(fmt::format("Normal: {}",
            mod->getSettingValue<int64_t>("ticks-normal")).c_str());
        m_wave->setString(fmt::format("Wave: {}",
            mod->getSettingValue<int64_t>("ticks-wave")).c_str());

        std::string extra = mod->getSettingValue<bool>("debug-overlay") ? "Log: ON" : "Log: OFF";
#ifdef GEODE_IS_WINDOWS
        extra += mod->getSettingValue<bool>("show-console") ? "   Consola: ON" : "   Consola: OFF";
#endif
        m_extra->setString(extra.c_str());
    }

    void onToggle(CCObject* sender) {
        char const* keys[] = {"enabled", "debug-overlay", "show-console"};
        auto key = keys[sender->getTag()];
        Mod::get()->setSettingValue<bool>(key, !Mod::get()->getSettingValue<bool>(key));
        this->refresh();
    }

    void onStep(CCObject* sender) {
        int tag = sender->getTag();
        int const steps[] = {-4, -1, 1, 4};
        bool wave = tag >= 4;
        auto key = wave ? "ticks-wave" : "ticks-normal";
        int64_t value = Mod::get()->getSettingValue<int64_t>(key) + steps[tag % 4];
        int64_t max = wave ? 24 : 48;
        Mod::get()->setSettingValue<int64_t>(key, std::clamp<int64_t>(value, 0, max));
        this->refresh();
    }

    void onPreset(CCObject* sender) {
        applyPreset(sender->getTag());
        this->refresh();
    }

public:
    static BufferMenu* create() {
        auto ret = new BufferMenu();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

void toggleMenu() {
    auto scene = CCDirector::sharedDirector()->getRunningScene();
    if (!scene) return;

    if (auto open = scene->getChildByID("ai.predictivebuffer/menu")) {
        static_cast<BufferMenu*>(open)->onClose(nullptr);
        return;
    }

    // Pausa el nivel para que no mueras con el menu abierto
    if (auto pl = PlayLayer::get(); pl && !scene->getChildByType<PauseLayer>(0)) {
        pl->pauseGame(false);
    }

    auto menu = BufferMenu::create();
    if (!menu) return;
    menu->setID("ai.predictivebuffer/menu");
    menu->show();
}

#ifdef GEODE_IS_WINDOWS
void cyclePreset() {
    auto mod = Mod::get();
    int next = 0;
    if (mod->getSettingValue<bool>("enabled")) {
        for (int i = 0; i < PRESET_COUNT; i++) {
            if (PRESETS[i].normal == mod->getSettingValue<int64_t>("ticks-normal") &&
                PRESETS[i].wave == mod->getSettingValue<int64_t>("ticks-wave")) {
                next = i + 1;
                break;
            }
        }
    }
    if (next == PRESET_COUNT) mod->setSettingValue<bool>("enabled", false);
    else applyPreset(next);
}
#endif
}

#ifdef GEODE_IS_WINDOWS
$on_mod(Loaded) {
    setConsole(Mod::get()->getSettingValue<bool>("show-console"));
    listenForSettingChanges<bool>("show-console", [](bool show) { setConsole(show); });
}

$on_game(Loaded) {
    listenForKeybindSettingPresses("menu-keybind", [](Keybind const&, bool down, bool repeat, double) {
        if (down && !repeat) toggleMenu();
    });
    listenForKeybindSettingPresses("cycle-keybind", [](Keybind const&, bool down, bool repeat, double) {
        if (down && !repeat) cyclePreset();
    });
}
#endif

// Boton en el menu de pausa (para Android, y tambien sirve en PC)
class $modify(BufPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto sprite = ButtonSprite::create("PIB");
        sprite->setScale(0.5f);
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(BufPauseLayer::onBufferMenu));
        button->setPosition({30.f, 30.f});
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        menu->addChild(button);
        this->addChild(menu, 10);
    }

    void onBufferMenu(CCObject*) {
        toggleMenu();
    }
};