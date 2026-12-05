#pragma once
#include "raylib.h"
#include "Player.h"
#include "QuestManager.h"
#include <string>
#include <vector>
#include <unordered_map>

enum class DialogueIcon {
    Quest = 0,   // Zloty wykrzyknik (wazne / fabula)
    Talk = 1,    // Dymek (zwykla rozmowa)
    Trade = 2,   // Sakiewka
    Combat = 3,  // Miecze
    Exit = 4     // Koniec rozmowy / zamkniecie
};

// Warunki wyswietlenia opcji lub wyboru startowego wezla (tak jak w QuestManagerze)
struct DialogueCondition {
    int questId = -1;
    QuestState questState = QuestState::Active;
    int questStageId = -1;          // -1 = dowolny etap
    std::string requiredFlag = "";
    std::string requiredItemId = "";
    std::string forbiddenFlag = "";
};

// Akcje odpalane po wybraniu kwestii
struct DialogueAction {
    std::string triggerEvent = "";
    int startQuestId = -1;
    std::string setFlag = "";
};

struct DialogueChoice {
    std::string label;              // Krotka parafraza (2-4 slowa)
    int nextNodeId = -1;            // -1 konczy rozmowe
    DialogueIcon icon = DialogueIcon::Talk;
    bool isImportant = false;       // true = zloty tekst jak w Wiedzminie 3
    DialogueCondition condition = {};
    DialogueAction action = {};
    bool visited = false;           // Automatycznie szarzeje po kliknieciu
    bool hideWhenVisited = false;
};

struct DialogueNode {
    int id = 0;
    std::string speakerName;
    std::string text;               // Max 2 linijki ('\n' lamie wiersz)
    int nextNodeId = -1;            // Gdy brak wyborow (-1 = koniec rozmowy)
    std::vector<DialogueChoice> choices;
};

struct ConditionalStart {
    DialogueCondition condition;
    int startNodeId = 1;
};

struct DialogueTree {
    int id = 0;
    int defaultStartNodeId = 1;
    std::vector<ConditionalStart> conditionalStarts;
    std::vector<DialogueNode> nodes;
};

class DialogueManager {
public:
    void AddDialogue(const DialogueTree& tree);
    void Clear();

    void LoadAssets(const char* iconsPath = "assets/dialogue-icons.png");
    void Unload();

    void StartDialogue(
        int dialogueId,
        Vector2 playerPos,
        Vector2 npcPos,
        const Player& player,
        const QuestManager& questManager
    );

    void Update(float dt, Player& player, QuestManager& questManager);
    void ApplyCamera(Camera2D& camera, Vector2 defaultTarget, float dt) const;

    void DrawPrompt(
        const std::string& promptText,
        Vector2 screenPosition,
        DialogueIcon icon = DialogueIcon::Talk,
        bool isNew = true
    ) const;
    void DrawPrompt(
        const std::string& promptText,
        Vector2 screenPosition,
        Texture2D customIcon,
        bool isNew = true
    ) const;
    void DrawIcon(DialogueIcon icon, float x, float y, float scale, Color tint = WHITE) const;
    void Draw() const;

    bool IsActive() const { return active; }
    bool HasNewDialogue(int dialogueId, const Player& player, const QuestManager& questManager) const;

private:
    enum class State {
        Speaking,   // Tylko imie + napisy na dole
        Choosing    // Napisy znikaja, wyskakuje czysta lista wyborow
    };

    std::unordered_map<int, DialogueTree> dialogues;
    DialogueTree* activeTree = nullptr;
    int currentNodeId = -1;
    std::unordered_map<int, std::vector<int>> visitedStartNodes;
    std::unordered_map<int, std::unordered_map<int, std::vector<int>>> knownChoices;

    bool active = false;
    bool justStarted = false;
    State state = State::Speaking;

    std::vector<int> visibleChoiceIndices;
    int selectedChoice = 0;

    // Maszyna do pisania
    float visibleChars = 0.0f;
    float textSpeed = 50.0f;

    // Kinowe kadrowanie
    Vector2 focusPoint = { 0.0f, 0.0f };
    float letterboxProgress = 0.0f;

    Texture2D iconsTexture = { 0 };
    static constexpr int ICON_FRAME_SIZE = 11;

    DialogueNode* FindNode(DialogueTree* tree, int nodeId);
    const DialogueNode* FindNode(const DialogueTree* tree, int nodeId) const;

    bool CheckCondition(const DialogueCondition& cond, const Player& player, const QuestManager& qm) const;
    void EnterNode(int nodeId, const Player& player, const QuestManager& qm);
    void BuildVisibleChoices(const DialogueNode& node, const Player& player, const QuestManager& qm);
    void EndDialogue();

    void DrawPromptLayout(
        const std::string& promptText,
        Vector2 screenPosition,
        bool isNew,
        int& outIconX,
        int& outIconY,
        float& outScale,
        Color& outTint
    ) const;
    void DrawCenteredLines(const std::string& text, int centerX, int startY, int fontSize, Color color) const;
};