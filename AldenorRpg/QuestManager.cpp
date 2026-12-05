#include "QuestManager.h"
#include "Player.h"
#include <algorithm>

void QuestManager::AddQuest(const Quest& quest) {
    quests.push_back(quest);
}

void QuestManager::Clear() {
    quests.clear();
    worldEvents.clear();
    Flags.clear();
    hudNotification.clear();
    notificationTimer = 0.0f;
}

void QuestManager::StartQuest(int questId, Player& player) {
    Quest* quest = FindQuest(questId);
    if (!quest || quest->state != QuestState::NotStarted) return;

    quest->state = QuestState::Active;
    ShowNotification(TextFormat("Nowe Zadanie: %s", quest->name.c_str()));
    EnterStage(*quest, quest->currentStageId, player);
}

void QuestManager::TriggerEvent(const std::string& trigger, Player& player) {
    worldEvents[trigger] = true;
    bool worldStateChanged = false;

    for (Quest& quest : quests) {
        if (quest.state != QuestState::Active) continue;

        QuestStage* currentStage = FindStage(&quest, quest.currentStageId);
        if (!currentStage) continue;

        for (StageTransition& tr : currentStage->transitions) {
            bool isRequired = std::find(tr.triggers.begin(), tr.triggers.end(), trigger) != tr.triggers.end();
            bool alreadyDone = std::find(tr.completedTriggers.begin(), tr.completedTriggers.end(), trigger) != tr.completedTriggers.end();

            if (isRequired && !alreadyDone) {
                tr.completedTriggers.push_back(trigger);

                if (!tr.triggers.empty() && tr.completedTriggers.size() >= tr.triggers.size()) {
                    if (!tr.setFlag.empty()) {
                        Flags[tr.setFlag] = true;
                        worldStateChanged = true;
                    }
                    EnterStage(quest, tr.nextStageId, player);

                    if (quest.state == QuestState::Finished || quest.state == QuestState::Failed) {
                        worldStateChanged = true;
                    }
                }
            }
        }
    }

    if (worldStateChanged) {
        RefreshAvailableQuests();
    }
}

void QuestManager::RefreshAvailableQuests() {
    for (Quest& quest : quests) {
        if (quest.state != QuestState::Locked) continue;

        bool ConditionsMet = true;

        for (const std::string& flag : quest.conditions.flags) {
            if (!HasFlag(flag)) {
                ConditionsMet = false;
                break;
            }
        }

        for (int reqId : quest.conditions.questsCompleted) {
            if (GetQuestState(reqId) != QuestState::Finished) {
                ConditionsMet = false;
                break;
            }
        }

        for (int failId : quest.conditions.failedQuests) {
            if (GetQuestState(failId) != QuestState::Failed) {
                ConditionsMet = false;
                break;
            }
        }

        if (ConditionsMet) {
            quest.state = QuestState::NotStarted;
        }
    }
}

void QuestManager::Update(float dt) {
    if (notificationTimer > 0.0f) {
        notificationTimer -= dt;
        if (notificationTimer <= 0.0f) {
            hudNotification.clear();
        }
    }
}

void QuestManager::drawHUD() const {
    int panelW = 240;
    int x = GetScreenWidth() - panelW - 16;
    int y = 68;
    int activeCount = (int)std::count_if(quests.begin(), quests.end(), [](const Quest& quest) {
        return quest.state == QuestState::Active;
    });
    int panelH = 32 + std::max(1, activeCount) * 44;

    DrawRectangle(x - 10, y - 8, panelW + 10, panelH, Fade(BLACK, 0.6f));
    DrawText("Aktywne Zadania:", x, y, 18, GOLD);
    y += 24;

    bool hasActive = false;

    for (const Quest& quest : quests) {
        if (quest.state != QuestState::Active) continue;

        hasActive = true;
        const QuestStage* stage = FindStage(&quest, quest.currentStageId);
        const char* objective = stage ? stage->hudObjective.c_str() : "";

        DrawText(quest.name.c_str(), x, y, 16, WHITE);
        DrawText(objective, x, y + 20, 14, LIGHTGRAY);
        y += 44;
    }

    if (!hasActive) {
        DrawText("Brak aktywnych zadan", x, y, 15, LIGHTGRAY);
    }

    if (notificationTimer > 0.0f && !hudNotification.empty()) {
        int textW = MeasureText(hudNotification.c_str(), 20);
        int boxX = (GetScreenWidth() - textW) / 2;
        DrawRectangle(boxX - 12, 14, textW + 24, 32, Fade(BLACK, 0.75f));
        DrawText(hudNotification.c_str(), boxX, 20, 20, GOLD);
    }
}

bool QuestManager::HasFlag(const std::string& flag) const {
    auto it = Flags.find(flag);
    return (it != Flags.end() && it->second);
}

void QuestManager::SetFlag(const std::string& flag, bool value) {
    Flags[flag] = value;
}

QuestState QuestManager::GetQuestState(int questId) const {
    const Quest* quest = FindQuest(questId);
    return quest ? quest->state : QuestState::Locked;
}

int QuestManager::GetQuestStage(int questId) const {
    const Quest* quest = FindQuest(questId);
    return quest ? quest->currentStageId : -1;
}

const std::vector<Quest>& QuestManager::GetAllQuests() const {
    return quests;
}

Quest* QuestManager::FindQuest(int questId) {
    for (Quest& q : quests) {
        if (q.id == questId) return &q;
    }
    return nullptr;
}

const Quest* QuestManager::FindQuest(int questId) const {
    for (const Quest& q : quests) {
        if (q.id == questId) return &q;
    }
    return nullptr;
}

QuestStage* QuestManager::FindStage(Quest* quest, int stageId) {
    if (!quest) return nullptr;
    for (QuestStage& stage : quest->stages) {
        if (stage.stageId == stageId) return &stage;
    }
    return nullptr;
}

const QuestStage* QuestManager::FindStage(const Quest* quest, int stageId) const {
    if (!quest) return nullptr;
    for (const QuestStage& stage : quest->stages) {
        if (stage.stageId == stageId) return &stage;
    }
    return nullptr;
}

void QuestManager::EnterStage(Quest& quest, int newStageId, Player& player) {
    quest.currentStageId = newStageId;
    QuestStage* stage = FindStage(&quest, newStageId);
    if (!stage) return;

    if (stage->endState == QuestState::Finished) {
        quest.state = QuestState::Finished;
        player.coinCount += quest.quest_reward.gold;
        player.xp += quest.quest_reward.xp;

        ShowNotification(TextFormat("Ukonczono Zadanie: %s", quest.name.c_str()));
        return;
    }
    else if (stage->endState == QuestState::Failed) {
        quest.state = QuestState::Failed;
        ShowNotification(TextFormat("Niepowodzenie: %s", quest.name.c_str()));
        return;
    }

    // Backwards checking
    for (StageTransition& tr : stage->transitions) {
        for (const std::string& reqTrigger : tr.triggers) {
            auto it = worldEvents.find(reqTrigger);
            bool happenedBefore = (it != worldEvents.end() && it->second);
            bool alreadyCounted = std::find(tr.completedTriggers.begin(), tr.completedTriggers.end(), reqTrigger) != tr.completedTriggers.end();

            if (happenedBefore && !alreadyCounted) {
                tr.completedTriggers.push_back(reqTrigger);
            }

            if (!tr.triggers.empty() && tr.completedTriggers.size() >= tr.triggers.size()) {
                if (!tr.setFlag.empty()) {
                    Flags[tr.setFlag] = true;
                }
                EnterStage(quest, tr.nextStageId, player);
                return;
            }
        }
    }
}

void QuestManager::ShowNotification(const std::string& text) {
    hudNotification = text;
    notificationTimer = 3.5f;
}