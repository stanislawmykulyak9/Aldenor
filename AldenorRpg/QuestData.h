#pragma once
#include "QuestManager.h"
#include "raylib.h"

inline void InitQuest(QuestManager& qm) {
    Quest amuletQuest;
    amuletQuest.name = "Zaginiony Amulet";
    amuletQuest.id = 1;
    amuletQuest.state = QuestState::NotStarted;
    amuletQuest.currentStageId = 1;
    amuletQuest.quest_reward = { 50, 10 };

    amuletQuest.stages = {
        { 1, "Podnies amulet ze stolu [E]", QuestState::Active,{
            { { "pickup_necklace" },{}, 100, "has_amulet" }
        } },
        { 100, "", QuestState::Finished,{} }
    };
    qm.AddQuest(amuletQuest);

    Quest orcQuest;
    orcQuest.name = "Protector of the weak";
    orcQuest.id = 2;
    orcQuest.state = QuestState::NotStarted;
    orcQuest.currentStageId = 5;

    orcQuest.stages = {
        { 5, "Defeat the orc living nearby", QuestState::Active,{
            { { "kill_orc" },{}, 10, "orc_defeated" }
        } },
        { 10, "Talk with the villager", QuestState::Active,{
            { { "talk_with_villager" },{}, 100, "" }
        } },
        { 100, "", QuestState::Finished,{} }
    };
    qm.AddQuest(orcQuest);
}