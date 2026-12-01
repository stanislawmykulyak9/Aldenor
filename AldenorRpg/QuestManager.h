#pragma once
#include "raylib.h"
#include "Player.h"
#include <string>
#include <vector>
#include <unordered_map>

struct Reward {
    int xp = 0;
    int gold = 0;
};

enum class QuestState {
    Locked,
    NotStarted,
    Active,
    ReadyToTurnIn,
    Finished,
    Failed
};

struct QuestConditions {
    std::vector<int> questsCompleted;
    std::vector<int> failedQuests;
    std::vector<std::string> flags;
};

struct StageTransition {
    std::vector<std::string> triggers;
    std::vector<std::string> completedTriggers;
    int nextStageId = 0;
    std::string setFlag = "";
};

struct QuestStage {
    int stageId = 1;
    std::string hudObjective = "";
    QuestState endState = QuestState::Active;
    std::vector<StageTransition> transitions;
};

struct Quest {
    int id = 0;
    std::string name;
    QuestState state = QuestState::Locked;
    QuestConditions conditions;

    int currentStageId = 1;
    std::vector<QuestStage> stages;

    Reward quest_reward;
};

class QuestManager {
public:
    void AddQuest(const Quest& quest);
    void Clear();

    void StartQuest(int questId, Player& player);
    void TriggerEvent(const std::string& trigger, Player& player);
    void RefreshAvailableQuests();
    void Update(float dt);

    void drawHUD() const;

    bool HasFlag(const std::string& flag) const;
    void SetFlag(const std::string& flag, bool value = true);
    QuestState GetQuestState(int questId) const;
    int GetQuestStage(int questId) const;
    const std::vector<Quest>& GetAllQuests() const;

private:
    std::vector<Quest> quests;
    std::unordered_map<std::string, bool> worldEvents;
    std::unordered_map<std::string, bool> Flags;
    std::string hudNotification;
    float notificationTimer = 0.0f;

    Quest* FindQuest(int questId);
    const Quest* FindQuest(int questId) const;
    QuestStage* FindStage(Quest* quest, int stageId);
    const QuestStage* FindStage(const Quest* quest, int stageId) const;

    void EnterStage(Quest& quest, int newStageId, Player& player);
    void ShowNotification(const std::string& text);
};