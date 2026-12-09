#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <vector>
#include <string>
#include <set>
#include <cmath>
#include <algorithm>

using namespace geode::prelude;

class $modify(LevelRaterPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorPauseLayer::init(editorLayer)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Create a clean "Rate" button using GD's built-in star/rate sprite
        auto btnSprite = CCSprite::createWithSpriteFrameName("GJ_starBtn_001.png");
        btnSprite->setScale(0.85f);

        auto rateBtn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(LevelRaterPauseLayer::onRateLevel)
        );
        rateBtn->setID("rate-level-button"_spr);

        auto menu = CCMenu::create();
        menu->addChild(rateBtn);
        menu->setPosition({ winSize.width - 45.f, winSize.height / 2.f });
        menu->setID("rate-level-menu"_spr);
        this->addChild(menu);

        return true;
    }

    void onRateLevel(CCObject*) {
        auto editor = LevelEditorLayer::get();
        if (!editor || !editor->m_objects) {
            FLAlertLayer::create("Level Rater", "Could not read level objects!", "OK")->show();
            return;
        }

        int totalObjects = editor->m_objects->count();
        if (totalObjects == 0) {
            FLAlertLayer::create(
                "Level Score: 0.0 / 10",
                "Your level is completely empty!\n\n<cy>How to Improve:</c>\n- Place blocks, spikes, and jump orbs to build your layout first.\n- Pick a song and sync your jumps to the beat.",
                "Got It"
            )->show();
            return;
        }

        int triggerCount = 0;
        int moveOrRotateCount = 0;
        int colorOrPulseCount = 0;
        int portalCount = 0;
        int orbOrPadCount = 0;
        int startPosCount = 0;
        float maxX = 0.f;
        std::set<int> uniqueObjectIDs;
        std::set<int> gamemodesUsed;

        // Scan every object in the editor
        for (int i = 0; i < totalObjects; i++) {
            auto obj = static_cast<GameObject*>(editor->m_objects->objectAtIndex(i));
            if (!obj) continue;

            int id = obj->m_objectID;
            uniqueObjectIDs.insert(id);
            if (obj->getPositionX() > maxX) {
                maxX = obj->getPositionX();
            }

            // StartPos
            if (id == 31) {
                startPosCount++;
            }

            // Gamemode & Speed Portals
            if (id == 12 || id == 13 || id == 47 || id == 111 || id == 660 || id == 745 || id == 1331 || id == 1933) {
                portalCount++;
                gamemodesUsed.insert(id);
            } else if (id == 200 || id == 201 || id == 202 || id == 203 || id == 1334 || id == 10 || id == 11 || id == 45 || id == 46 || id == 99 || id == 101 || id == 286 || id == 287 || id == 289 || id == 291) {
                portalCount++;
            }

            // Orbs & Pads
            if (id == 35 || id == 36 || id == 84 || id == 140 || id == 141 || id == 1022 || id == 1330 || id == 1332 || id == 1333 || id == 1704 || id == 1751 || id == 67 || id == 140) {
                orbOrPadCount++;
            }

            // Common Triggers (Color, Move, Pulse, Alpha, Toggle, Spawn, Rotate, Follow, Shake, Scale, Camera, Shader, Area)
            if (id == 29 || id == 30 || id == 105 || id == 744 || id == 899 || id == 900 || id == 915 ||
                id == 901 || id == 1006 || id == 1007 || id == 1049 || id == 1268 || id == 1346 || id == 1347 ||
                id == 1520 || id == 1585 || id == 1595 || id == 1611 || id == 1616 || id == 1811 || id == 1814 ||
                id == 1815 || id == 1817 || id == 1912 || id == 1913 || id == 1914 || id == 1916 || id == 1932 ||
                id == 1934 || id == 1935 || id == 2067 || id == 2068 || id == 2903 || id == 2904 || id == 2905 ||
                id == 2907 || id == 2909 || id == 2910 || id == 2911 || id == 2912 || id == 2913 || id == 2914 ||
                id == 2915 || id == 2916 || id == 2917 || id == 2919 || id == 2920 || id == 2921 || id == 2922 ||
                id == 2923 || id == 2924 || id == 2999 || id == 3006 || id == 3007 || id == 3008 || id == 3009 ||
                id == 3010 || id == 3011 || id == 3016 || id == 3017 || id == 3018 || id == 3019 || id == 3020 ||
                id == 3021 || id == 3022 || id == 3023 || id == 3024 || id == 3600 || id == 3602 || id == 3603 ||
                id == 3604 || id == 3605 || id == 3606 || id == 3607 || id == 3608 || id == 3609 || id == 3612 ||
                id == 3613 || id == 3614 || id == 3615 || id == 3617 || id == 3618 || id == 3619 || id == 3620) {
                triggerCount++;
                if (id == 901 || id == 1346 || id == 2067) moveOrRotateCount++;
                if (id == 29 || id == 30 || id == 105 || id == 744 || id == 899 || id == 900 || id == 915 || id == 1006 || id == 1007) colorOrPulseCount++;
            }
        }

        // Calculate 5 category scores (0.0 to 2.0 each = 10.0 max)
        float lengthBlocks = maxX / 30.f;
        float density = (lengthBlocks > 10.f) ? (static_cast<float>(totalObjects) / lengthBlocks) : 0.f;

        // 1. Decoration & Object Density (0-2)
        float decoScore = 0.5f;
        if (density >= 15.f && totalObjects <= 80000) decoScore = 2.0f;
        else if (density >= 8.f) decoScore = 1.5f;
        else if (density >= 3.f) decoScore = 1.0f;
        if (totalObjects > 90000) decoScore -= 0.5f; // Lag penalty

        // 2. Triggers & Effects (0-2)
        float triggerScore = 0.0f;
        if (triggerCount >= 40) triggerScore = 2.0f;
        else if (triggerCount >= 15) triggerScore = 1.5f;
        else if (triggerCount >= 5) triggerScore = 1.0f;
        else if (triggerCount >= 1) triggerScore = 0.5f;

        // 3. Gameplay Variety (0-2)
        float gameplayScore = 0.5f;
        if (gamemodesUsed.size() >= 4 && orbOrPadCount >= 10) gameplayScore = 2.0f;
        else if (gamemodesUsed.size() >= 2 && orbOrPadCount >= 4) gameplayScore = 1.5f;
        else if (portalCount >= 1 || orbOrPadCount >= 2) gameplayScore = 1.0f;

        // 4. Length & Pacing (0-2)
        float lengthScore = 0.5f;
        if (lengthBlocks >= 900.f) lengthScore = 2.0f;       // ~60s+ (Long/XL)
        else if (lengthBlocks >= 450.f) lengthScore = 1.5f;  // ~30s+ (Medium)
        else if (lengthBlocks >= 150.f) lengthScore = 1.0f;  // ~10s+ (Short)

        // 5. Polish & Block Variety (0-2)
        float polishScore = 0.5f;
        if (uniqueObjectIDs.size() >= 35) polishScore += 1.0f;
        else if (uniqueObjectIDs.size() >= 15) polishScore += 0.5f;
        if (startPosCount == 0) polishScore += 0.5f;

        float totalScore = std::clamp(decoScore + triggerScore + gameplayScore + lengthScore + polishScore, 0.0f, 10.0f);

        // Generate personalized improvement feedback
        std::vector<std::string> tips;

        if (startPosCount > 0) {
            tips.push_back(fmt::format("- Remove your <cr>{} StartPos</c> object(s) before publishing so players start at 0%.", startPosCount));
        }
        if (density < 6.0f) {
            tips.push_back("- <cy>Boost Decoration:</c> Your structures look like a bare layout. Add block detailing, glow, air deco, and custom backgrounds.");
        }
        if (colorOrPulseCount < 3) {
            tips.push_back("- <cg>Add Pulses & Colors:</c> Use Pulse and Color triggers synced to the music beats to bring the level alive.");
        }
        if (moveOrRotateCount < 2) {
            tips.push_back("- <cb>Add Movement:</c> Use Move or Rotate triggers on platforms, saws, or backgrounds so the level feels dynamic.");
        }
        if (gamemodesUsed.size() < 3) {
            tips.push_back("- <co>Mix Up Gameplay:</c> Add more gamemode or speed portals (Ship, Wave, Ball, Spider) so sections feel distinct.");
        }
        if (orbOrPadCount < 5) {
            tips.push_back("- <cy>Use Orbs & Pads:</c> Add jump orbs, dash orbs, and pads to create smoother, more engaging platforming flow.");
        }
        if (lengthBlocks < 450.f) {
            tips.push_back("- <cg>Extend Length:</c> Build past ~30 seconds (Medium length) to give your level a full intro, drop, and ending.");
        }
        if (totalObjects > 85000) {
            tips.push_back("- <cr>Optimize Lag:</c> You have over 85k objects! Add an LDM (Low Detail Mode) group for mobile players.");
        }
        if (tips.empty()) {
            tips.push_back("- <cg>Great Balance!</c> Focus on playtesting transitions for blind jumps and refining color contrast.");
        }

        // Build final feedback message (top 3 actionable tips)
        std::string feedbackText = fmt::format(
            "<cg>Objects:</c> {}  |  <cb>Triggers:</c> {}  |  <co>Portals:</c> {}\n\n<cy>What to Improve Next:</c>\n",
            totalObjects, triggerCount, portalCount
        );

        int maxTips = std::min<int>(3, tips.size());
        for (int i = 0; i < maxTips; i++) {
            feedbackText += tips[i] + "\n";
        }

        std::string title = fmt::format("Level Rating: {:.1f} / 10", totalScore);
        FLAlertLayer::create(title.c_str(), feedbackText, "Back to Editor")->show();
    }
};
