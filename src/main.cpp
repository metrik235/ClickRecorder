#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <fstream>
#include <vector>
#include <chrono>

using namespace geode::prelude;

struct ClickEvent {
    bool down;
    int button;
    bool player1;
    long long time;
};

static PlayLayer* currentLayer = nullptr;
static std::vector<ClickEvent> events;
static std::chrono::steady_clock::time_point startTime;

class $modify(ClickRecorderPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;

        currentLayer = this;
        events.clear();
        startTime = std::chrono::steady_clock::now();

        return true;
    }

    void onQuit() {
        if (currentLayer == this) {
            auto path = Mod::get()->getSaveDir() / "recording.txt";
            std::ofstream file(path);

            for (auto const& event : events) {
                file << event.time << " "
                     << event.button << " "
                     << event.down << " "
                     << event.player1 << "\n";
            }

            file.close();
            currentLayer = nullptr;
            events.clear();
        }

        PlayLayer::onQuit();
    }
};

class $modify(ClickRecorderGameLayer, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        if (static_cast<GJBaseGameLayer*>(currentLayer) == this) {
            auto elapsed = std::chrono::duration_cast<
                std::chrono::milliseconds
            >(std::chrono::steady_clock::now() - startTime).count();

            events.push_back({down, button, isPlayer1, elapsed});
        }

        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }
};
