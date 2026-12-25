#include <Geode/Geode.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/binding/GJBaseGameLayer.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>

using namespace geode::prelude;

// The level that can currently take player input, or nullptr.
static GJBaseGameLayer* activeLayer() {
    if (auto play = PlayLayer::get()) {
        if (play->m_isPaused || play->m_hasCompletedLevel) return nullptr;
        return play;
    }
    if (auto editor = LevelEditorLayer::get()) {
        if (editor->m_playbackMode == PlaybackMode::Playing) return editor;
    }
    return nullptr;
}

static void bindPlayer(std::string const& key, PlayerButton button, bool player1) {
    listenForKeybindSettingPresses(key, [button, player1](Keybind const&, bool down, bool repeat, double) {
        if (repeat) return;
        // A release is always passed on, so a button can't get stuck after pausing.
        GJBaseGameLayer* layer = activeLayer();
        if (!layer && !down) layer = PlayLayer::get();
        if (layer) layer->handleButton(down, static_cast<int>(button), player1);
    });
}

// Actions that only make sense while playing a level (not in the editor).
static void bindLevelAction(std::string const& key, void (*action)(PlayLayer*)) {
    listenForKeybindSettingPresses(key, [action](Keybind const&, bool down, bool repeat, double) {
        if (!down || repeat) return;
        auto play = PlayLayer::get();
        if (!play || play->m_isPaused || play->m_hasCompletedLevel) return;
        action(play);
    });
}

$on_game(Loaded) {
    bindPlayer("p1-jump", PlayerButton::Jump, true);
    bindPlayer("p1-left", PlayerButton::Left, true);
    bindPlayer("p1-right", PlayerButton::Right, true);
    bindPlayer("p2-jump", PlayerButton::Jump, false);
    bindPlayer("p2-left", PlayerButton::Left, false);
    bindPlayer("p2-right", PlayerButton::Right, false);

    bindLevelAction("restart", [](PlayLayer* p) { p->resetLevel(); });
    bindLevelAction("restart-start", [](PlayLayer* p) { p->resetLevelFromStart(); });
    bindLevelAction("practice", [](PlayLayer* p) { p->togglePracticeMode(!p->m_isPracticeMode); });
    bindLevelAction("place-checkpoint", [](PlayLayer* p) {
        if (p->m_isPracticeMode) p->markCheckpoint();
    });
    bindLevelAction("remove-checkpoint", [](PlayLayer* p) {
        if (p->m_isPracticeMode) p->removeCheckpoint(false);
    });
    bindLevelAction("pause", [](PlayLayer* p) { p->pauseGame(false); });
}
